#include <iostream>
#include <vector>

// Single-translation-unit modular includes
#include "validation.cpp"
#include "calculate_price.cpp"
#include "currency.cpp"
#include "counter.cpp"
#include "ledger.cpp"
#include "display.cpp"
#include "exchange.cpp"
#include "menu.cpp"

int main() {
    try {
        // Initialize supported currencies with configurable spreads (2% default)
        std::vector<Currency> currencies = {
            Currency("US Dollar", "USD", 85.00, 0.02, 0.02),
            Currency("Euro", "EUR", 92.00, 0.02, 0.02),
            Currency("British Pound", "GBP", 108.00, 0.02, 0.02)
        };

        // Initialize corresponding counter balances (INR cash, Foreign stock)
        std::vector<Counter> counters = {
            Counter(500000.00, 5000.00),
            Counter(400000.00, 3000.00),
            Counter(400000.00, 2000.00)
        };

        runMenu(currencies, counters);
    } catch (const std::exception& ex) {
        std::cerr << "Fatal Initialization Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
