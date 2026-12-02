#include <iomanip>
#include <iostream>
#include <string>

class Currency;

class Counter {
private:
    double baseCashINR;
    double foreignStock;

public:
    // Default constructor
    Counter() : baseCashINR(500000.0), foreignStock(5000.0) {}

    // Parameterized constructor with validation
    Counter(double initialBaseCashINR, double initialForeignStock)
        : baseCashINR(initialBaseCashINR), foreignStock(initialForeignStock) {
        validateNonNegativeBalance(baseCashINR, "Base currency (INR) cash");
        validateNonNegativeBalance(foreignStock, "Foreign currency stock");
    }

    // Friend function declaration: grants access to private cash balances
    friend bool exchange(Currency& currency, Counter& counter, double amount);

    // Displays current counter balances
    void displayBalances(const std::string& foreignCode) const {
        std::cout << std::fixed << std::setprecision(2)
                  << "  Base Cash (INR): " << std::setw(12) << baseCashINR << " INR"
                  << " | Foreign Stock (" << foreignCode << "): " << foreignStock << " " << foreignCode << "\n";
    }

    // Allows authorized addition of base INR cash
    void addBaseCash(double amount) {
        validateNonNegativeBalance(amount, "Added INR cash");
        if (amount == 0.0) {
            throw std::invalid_argument("Added INR cash must be greater than zero.");
        }
        double updatedCash = roundToTwoDecimalPlaces(baseCashINR + amount);
        validateNonNegativeBalance(updatedCash, "Base currency (INR) cash");
        baseCashINR = updatedCash;
    }

    // Allows authorized addition of foreign currency stock
    void addForeignStock(double amount) {
        validateNonNegativeBalance(amount, "Added foreign stock");
        if (amount == 0.0) {
            throw std::invalid_argument("Added foreign stock must be greater than zero.");
        }
        double updatedStock = roundToTwoDecimalPlaces(foreignStock + amount);
        validateNonNegativeBalance(updatedStock, "Foreign currency stock");
        foreignStock = updatedStock;
    }
};
