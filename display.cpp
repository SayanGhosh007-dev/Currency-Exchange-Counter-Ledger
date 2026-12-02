#include <iomanip>
#include <iostream>
#include <vector>

// Displays all available currencies and their market rates
void displayAvailableCurrencies(const std::vector<Currency>& currencies) {
    std::cout << "\n========================================\n";
    std::cout << "          AVAILABLE CURRENCIES\n";
    std::cout << "========================================\n";
    for (size_t i = 0; i < currencies.size(); ++i) {
        std::cout << (i + 1) << ". ";
        currencies[i].displayInfo();
    }
    std::cout << "========================================\n";
}

// Displays counter cash balances for all supported currencies
void displayAllCounterBalances(const std::vector<Currency>& currencies,
                               const std::vector<Counter>& counters) {
    std::cout << "\n========================================\n";
    std::cout << "         COUNTER CASH BALANCES\n";
    std::cout << "========================================\n";
    for (size_t i = 0; i < currencies.size(); ++i) {
        std::cout << "[" << currencies[i].getCode() << " Counter]\n";
        counters[i].displayBalances(currencies[i].getCode());
    }
    std::cout << "========================================\n";
}

// Displays market, buying, and selling rates for all currencies
void displayAllExchangeRates(const std::vector<Currency>& currencies) {
    std::cout << "\n====================================================================\n";
    std::cout << "                       CURRENT EXCHANGE RATES\n";
    std::cout << "====================================================================\n";
    for (const auto& curr : currencies) {
        curr.displayRates();
    }
    std::cout << "====================================================================\n";
}

// Displays a formatted summary of a completed or failed transaction
void displayTransactionResult(const TransactionRecord& record) {
    std::cout << "\n----------------------------------------\n";
    std::cout << "          TRANSACTION RECEIPT\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Transaction ID : " << record.id << "\n";
    std::cout << "Date & Time    : " << record.timestamp << "\n";
    std::cout << "Currency       : " << record.currencyName << " (" << record.currencyCode << ")\n";
    std::cout << "Type           : " << record.type << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Foreign Amount : " << std::setprecision(10) << std::defaultfloat
              << record.foreignAmount << " " << record.currencyCode << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Applied Rate   : " << record.appliedRate << " INR\n";
    std::cout << "Spread         : " << record.spreadPercent << "%\n";
    std::cout << "Total INR      : " << record.totalINR << " INR\n";
    std::cout << "Status         : " << record.status << "\n";
    if (record.status == "FAILED") {
        std::cout << "Reason         : " << record.failureReason << "\n";
    }
    std::cout << "----------------------------------------\n";
}
