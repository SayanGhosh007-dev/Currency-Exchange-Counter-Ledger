#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

// Validates that a currency name and code are non-empty.
void validateCurrencyInfo(const std::string& name, const std::string& code) {
    if (name.empty()) {
        throw std::invalid_argument("Currency name cannot be empty.");
    }
    if (code.empty() || code.length() > 5) {
        throw std::invalid_argument("Currency code must be 1 to 5 characters.");
    }
}

// Validates that an exchange rate is strictly positive.
void validateExchangeRate(double rate) {
    if (!std::isfinite(rate) || rate <= 0.0) {
        throw std::invalid_argument("Exchange rate must be greater than zero.");
    }
}

// Validates that a spread percentage (as a decimal, e.g. 0.02 for 2%) is valid.
void validateSpread(double spread) {
    if (!std::isfinite(spread) || spread < 0.0 || spread >= 1.0) {
        throw std::invalid_argument("Spread must be between 0.0 (0%) and 1.0 (100%).");
    }
}

double roundToTwoDecimalPlaces(double value) {
    long double scaled = static_cast<long double>(value) * 100.0L;
    if (!std::isfinite(scaled)) {
        throw std::overflow_error("Amount exceeds the supported range.");
    }
    long double rounded = std::round(scaled) / 100.0L;
    if (!std::isfinite(rounded) ||
        std::fabs(rounded) > static_cast<long double>(std::numeric_limits<double>::max())) {
        throw std::overflow_error("Amount exceeds the supported range.");
    }
    return static_cast<double>(rounded);
}

// Validates that a stock/cash balance is non-negative.
void validateNonNegativeBalance(double balance, const std::string& label) {
    if (!std::isfinite(balance) || balance < 0.0) {
        throw std::invalid_argument(label + " must be finite and non-negative.");
    }
    long double minorUnits = static_cast<long double>(balance) * 100.0L;
    if (!std::isfinite(minorUnits) ||
        std::fabs(minorUnits - std::round(minorUnits)) > 1e-9L ||
        (balance != 0.0 && std::round(minorUnits) == 0.0L)) {
        throw std::invalid_argument(label + " cannot have more than two decimal places.");
    }
}

// Validates that a transaction amount is non-zero.
void validateTransactionAmount(double amount) {
    if (!std::isfinite(amount) || amount == 0.0) {
        throw std::invalid_argument("Transaction amount must be finite and non-zero.");
    }
    long double minorUnits = std::fabs(static_cast<long double>(amount)) * 100.0L;
    if (!std::isfinite(minorUnits) ||
        std::fabs(minorUnits - std::round(minorUnits)) > 1e-9L ||
        std::round(minorUnits) == 0.0L) {
        throw std::invalid_argument("Transaction amount cannot have more than two decimal places.");
    }
}

// Validates that the counter has enough foreign currency stock for a SELL transaction.
void validateForeignStockAvailability(double availableStock, double requiredAmount) {
    if (requiredAmount > availableStock) {
        throw std::runtime_error("Insufficient foreign currency stock available at counter.");
    }
}

// Validates that the counter has enough base currency (INR) cash for a BUY transaction.
void validateBaseCashAvailability(double availableCashINR, double requiredINR) {
    if (requiredINR > availableCashINR) {
        throw std::runtime_error("Insufficient base currency (INR) cash available at counter.");
    }
}

// Safely reads an integer from std::cin, throwing on non-numeric input.
int readValidatedInt(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin >> std::ws, line)) {
        throw std::runtime_error("Input stream ended.");
    }
    std::istringstream input(line);
    int value;
    std::string extra;
    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument("Invalid input: expected a numeric integer.");
    }
    return value;
}

// Safely reads a positive double from std::cin, throwing on non-numeric or non-positive input.
double readValidatedPositiveDouble(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin >> std::ws, line)) {
        throw std::runtime_error("Input stream ended.");
    }
    std::istringstream input(line);
    double value;
    std::string extra;
    if (!(input >> value) || (input >> extra)) {
        throw std::invalid_argument("Invalid input: expected a numeric value.");
    }
    if (!std::isfinite(value) || value <= 0.0) {
        throw std::invalid_argument("Amount must be finite and greater than zero.");
    }
    return value;
}
