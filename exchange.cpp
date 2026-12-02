#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

// Friend function of both Currency and Counter.
// Signed amount convention:
//   amount > 0 : Counter SELLS foreign currency (customer buys foreign currency, pays INR)
//   amount < 0 : Counter BUYS foreign currency (customer sells foreign currency, receives INR)
bool exchange(Currency& currency, Counter& counter, double amount) {
    TransactionRecord record;
    record.timestamp = getCurrentTimestamp();
    record.currencyName = currency.name;
    record.currencyCode = currency.code;
    record.foreignAmount = std::abs(amount);
    record.appliedRate = 0.0;
    record.spreadPercent = 0.0;
    record.totalINR = 0.0;
    record.status = "FAILED";
    record.failureReason = "N/A";
    record.id = getNextTransactionId(LEDGER_FILE);

    try {
        bool isSell = (amount > 0.0);
        if (amount > 0.0) {
            record.type = "SELL";
        } else if (amount < 0.0) {
            record.type = "BUY";
        } else {
            record.type = "INVALID";
        }
        validateTransactionAmount(amount);

        // Access private members of Currency directly via friend privilege
        double spread = isSell ? currency.sellSpread : currency.buySpread;
        record.spreadPercent = spread * 100.0;
        record.appliedRate = isSell
            ? calculateSellingRate(currency.marketRate, spread)
            : calculateBuyingRate(currency.marketRate, spread);
        if (!std::isfinite(record.appliedRate) || record.appliedRate <= 0.0) {
            throw std::overflow_error("Applied exchange rate is outside the supported range.");
        }
        long double totalINR = static_cast<long double>(record.foreignAmount) *
                               static_cast<long double>(record.appliedRate);
        if (!std::isfinite(totalINR) ||
            totalINR > static_cast<long double>(std::numeric_limits<double>::max())) {
            throw std::overflow_error("Transaction total exceeds the supported range.");
        }
        record.totalINR = roundToTwoDecimalPlaces(static_cast<double>(totalINR));
        if (record.totalINR <= 0.0) {
            throw std::invalid_argument("Transaction total must be at least 0.01 INR.");
        }

        // Access private members of Counter directly via friend privilege
        double updatedCash;
        double updatedStock;
        if (isSell) {
            validateForeignStockAvailability(counter.foreignStock, record.foreignAmount);
            updatedStock = roundToTwoDecimalPlaces(counter.foreignStock - record.foreignAmount);
            updatedCash = roundToTwoDecimalPlaces(counter.baseCashINR + record.totalINR);
        } else {
            validateBaseCashAvailability(counter.baseCashINR, record.totalINR);
            updatedStock = roundToTwoDecimalPlaces(counter.foreignStock + record.foreignAmount);
            updatedCash = roundToTwoDecimalPlaces(counter.baseCashINR - record.totalINR);
        }
        validateNonNegativeBalance(updatedCash, "Base currency (INR) cash");
        validateNonNegativeBalance(updatedStock, "Foreign currency stock");

        record.status = "SUCCESS";
        record.failureReason = "N/A";
        writeLedgerRecord(LEDGER_FILE, record);
        counter.baseCashINR = updatedCash;
        counter.foreignStock = updatedStock;
        displayTransactionResult(record);
        return true;

    } catch (const std::exception& ex) {
        record.status = "FAILED";
        record.failureReason = ex.what();
        try {
            writeLedgerRecord(LEDGER_FILE, record);
        } catch (const std::exception& fileEx) {
            std::cerr << "Ledger Error: " << fileEx.what() << "\n";
        }
        displayTransactionResult(record);
        std::cerr << "Transaction Failed: " << ex.what() << "\n";
        return false;
    }
}
