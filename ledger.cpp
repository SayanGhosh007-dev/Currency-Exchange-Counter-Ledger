#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

const std::string LEDGER_FILE = "transaction_ledger.txt";

struct TransactionRecord {
    int id;
    std::string timestamp;
    std::string currencyName;
    std::string currencyCode;
    std::string type;          // "BUY" or "SELL"
    double foreignAmount;
    double appliedRate;
    double spreadPercent;
    double totalINR;
    std::string status;        // "SUCCESS" or "FAILED"
    std::string failureReason; // "N/A" if SUCCESS
};

// Returns current local date and time as "YYYY-MM-DD HH:MM:SS"
std::string getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
    return std::string(buffer);
}

// Reads existing ledger file to determine the next sequential transaction ID
int getNextTransactionId(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return 1; // File does not exist yet; start at ID 1
    }

    int maxId = 0;
    std::size_t lineNumber = 0;
    std::string line;
    while (std::getline(inFile, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idToken;
        if (std::getline(ss, idToken, '|')) {
            long long parsedId;
            std::size_t parsed = 0;
            try {
                parsedId = std::stoll(idToken, &parsed);
            } catch (const std::exception& ex) {
                std::cerr << "Warning: skipping malformed ledger ID on line "
                          << lineNumber << ": " << ex.what() << "\n";
                continue;
            }
            if (parsed != idToken.length() || parsedId < 0) {
                std::cerr << "Warning: skipping malformed ledger ID on line "
                          << lineNumber << ".\n";
                continue;
            }
            if (parsedId > std::numeric_limits<int>::max()) {
                throw std::overflow_error("Transaction ID exceeds the supported range.");
            }
            int id = static_cast<int>(parsedId);
            if (id > maxId) {
                maxId = id;
            }
        }
    }
    if (maxId == std::numeric_limits<int>::max()) {
        throw std::overflow_error("Transaction ID limit reached.");
    }
    return maxId + 1;
}

// Appends a single transaction record to the ledger file
void writeLedgerRecord(const std::string& filename, const TransactionRecord& record) {
    std::ofstream outFile(filename, std::ios::app);
    if (!outFile.is_open()) {
        throw std::runtime_error("Failed to open ledger file for writing: " + filename);
    }

    outFile << record.id << "|"
            << record.timestamp << "|"
            << record.currencyName << "|"
            << record.currencyCode << "|"
            << record.type << "|"
            << std::defaultfloat << std::setprecision(15)
            << record.foreignAmount << "|"
            << record.appliedRate << "|"
            << std::fixed << std::setprecision(2)
            << record.spreadPercent << "|"
            << record.totalINR << "|"
            << record.status << "|"
            << record.failureReason << "\n";

    outFile.flush();
    if (outFile.fail()) {
        throw std::runtime_error("Failed while writing to ledger file: " + filename);
    }
    outFile.close();
    if (outFile.fail()) {
        throw std::runtime_error("Failed while closing ledger file: " + filename);
    }
}

// Reads all valid transaction records from the ledger file
std::vector<TransactionRecord> readLedgerRecords(const std::string& filename) {
    std::vector<TransactionRecord> records;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return records; // Return empty vector if file doesn't exist yet
    }

    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(inFile, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> fields;
        while (std::getline(ss, token, '|')) {
            fields.push_back(token);
        }
        try {
            if (fields.size() != 11) {
                throw std::invalid_argument("expected 11 pipe-separated fields");
            }
            TransactionRecord rec;
            std::size_t parsed = 0;
            rec.id = std::stoi(fields[0], &parsed);
            if (parsed != fields[0].length()) {
                throw std::invalid_argument("invalid transaction ID");
            }
            rec.timestamp = fields[1];
            rec.currencyName = fields[2];
            rec.currencyCode = fields[3];
            rec.type = fields[4];
            rec.foreignAmount = std::stod(fields[5], &parsed);
            if (parsed != fields[5].length()) throw std::invalid_argument("invalid foreign amount");
            rec.appliedRate = std::stod(fields[6], &parsed);
            if (parsed != fields[6].length()) throw std::invalid_argument("invalid applied rate");
            rec.spreadPercent = std::stod(fields[7], &parsed);
            if (parsed != fields[7].length()) throw std::invalid_argument("invalid spread");
            rec.totalINR = std::stod(fields[8], &parsed);
            if (parsed != fields[8].length()) throw std::invalid_argument("invalid INR total");
            rec.status = fields[9];
            rec.failureReason = fields[10];
            if (rec.status != "SUCCESS" && rec.status != "FAILED") {
                throw std::invalid_argument("invalid transaction status");
            }
            if (rec.type != "BUY" && rec.type != "SELL" && rec.type != "INVALID") {
                throw std::invalid_argument("invalid transaction type");
            }
            if (rec.status == "SUCCESS" &&
                (!std::isfinite(rec.foreignAmount) || !std::isfinite(rec.appliedRate) ||
                 !std::isfinite(rec.spreadPercent) || !std::isfinite(rec.totalINR) ||
                 rec.id <= 0 || rec.foreignAmount <= 0.0 || rec.appliedRate <= 0.0 ||
                 rec.spreadPercent < 0.0 || rec.spreadPercent >= 100.0 ||
                 rec.totalINR <= 0.0)) {
                throw std::invalid_argument("successful transaction contains invalid financial fields");
            }
            records.push_back(rec);
        } catch (const std::exception& ex) {
            std::cerr << "Warning: skipping malformed ledger record on line "
                      << lineNumber << ": " << ex.what() << "\n";
        }
    }
    return records;
}

// Displays all historical transaction records in a formatted table
void displayLedger(const std::string& filename) {
    std::vector<TransactionRecord> records = readLedgerRecords(filename);
    std::cout << "\n========================================================================================================\n";
    std::cout << "                                      TRANSACTION LEDGER HISTORY\n";
    std::cout << "========================================================================================================\n";

    if (records.empty()) {
        std::cout << "No transaction records found.\n";
        std::cout << "========================================================================================================\n";
        return;
    }

    std::cout << std::left
              << std::setw(5) << "ID"
              << std::setw(21) << "Date & Time"
              << std::setw(7) << "Code"
              << std::setw(6) << "Type"
              << std::setw(11) << "Amount"
              << std::setw(9) << "Rate"
              << std::setw(8) << "Spread"
              << std::setw(13) << "Total (INR)"
              << std::setw(9) << "Status"
              << "Reason\n";
    std::cout << "--------------------------------------------------------------------------------------------------------\n";

    for (const auto& rec : records) {
        std::ostringstream spreadText;
        spreadText << std::fixed << std::setprecision(2) << rec.spreadPercent << "%";
        std::cout << std::left
                  << std::setw(5) << rec.id
                  << std::setw(21) << rec.timestamp
                  << std::setw(7) << rec.currencyCode
                  << std::setw(6) << rec.type
                  << std::setw(11) << std::setprecision(10) << std::defaultfloat << rec.foreignAmount
                  << std::setw(9) << rec.appliedRate
                  << std::setw(8) << spreadText.str()
                  << std::setw(13) << std::fixed << std::setprecision(2) << rec.totalINR
                  << std::setw(9) << rec.status
                  << rec.failureReason << "\n";
    }
    std::cout << "========================================================================================================\n";
}

// Displays summary statistics of all recorded transactions
void displayTransactionSummary(const std::string& filename) {
    std::vector<TransactionRecord> records = readLedgerRecords(filename);
    int successCount = 0;
    int failedCount = 0;
    std::map<std::string, std::pair<double, double> > foreignTotals;
    double totalINRExchanged = 0.0;

    for (const auto& rec : records) {
        if (rec.status == "SUCCESS") {
            ++successCount;
            if (rec.type == "BUY") {
                foreignTotals[rec.currencyCode].first += rec.foreignAmount;
            } else if (rec.type == "SELL") {
                foreignTotals[rec.currencyCode].second += rec.foreignAmount;
            }
            totalINRExchanged += rec.totalINR;
        } else {
            ++failedCount;
        }
    }

    std::cout << "\n========================================\n";
    std::cout << "          TRANSACTION SUMMARY\n";
    std::cout << "========================================\n";
    std::cout << "Total Successful Transactions : " << successCount << "\n";
    std::cout << "Total Failed Transactions     : " << failedCount << "\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& totals : foreignTotals) {
        std::cout << "Foreign Currency Bought (" << totals.first << "): "
                  << totals.second.first << "\n";
        std::cout << "Foreign Currency Sold (" << totals.first << "): "
                  << totals.second.second << "\n";
    }
    std::cout << "Total INR Exchanged           : " << totalINRExchanged << " INR\n";
    std::cout << "========================================\n";
}
