#include <iostream>
#include <stdexcept>
#include <vector>

// Helper to select a currency index from the available list
size_t selectCurrencyIndex(const std::vector<Currency>& currencies) {
    displayAvailableCurrencies(currencies);
    int choice = readValidatedInt("Select currency (1-" + std::to_string(currencies.size()) + "): ");
    if (choice < 1 || static_cast<size_t>(choice) > currencies.size()) {
        throw std::out_of_range("Invalid currency selection.");
    }
    return static_cast<size_t>(choice - 1);
}

// Handles Feature 3: Exchange Currency
void handleExchangeMenu(std::vector<Currency>& currencies, std::vector<Counter>& counters) {
    size_t idx = selectCurrencyIndex(currencies);
    std::cout << "\nSelect Transaction Type:\n";
    std::cout << "1. BUY Foreign Currency (Counter buys from customer)\n";
    std::cout << "2. SELL Foreign Currency (Counter sells to customer)\n";
    int typeChoice = readValidatedInt("Enter choice (1-2): ");
    if (typeChoice != 1 && typeChoice != 2) {
        throw std::invalid_argument("Invalid transaction type selection.");
    }

    double amount = readValidatedPositiveDouble("Enter foreign currency amount (" + currencies[idx].getCode() + "): ");
    // Positive amount = SELL, Negative amount = BUY
    double signedAmount = (typeChoice == 2) ? amount : -amount;
    exchange(currencies[idx], counters[idx], signedAmount);
}

// Handles Feature 6: Update Exchange Rate
void handleUpdateRateMenu(std::vector<Currency>& currencies) {
    size_t idx = selectCurrencyIndex(currencies);
    double newRate = readValidatedPositiveDouble("Enter new market exchange rate (INR per 1 " + currencies[idx].getCode() + "): ");
    currencies[idx].updateMarketRate(newRate);
    std::cout << "Market exchange rate updated successfully for " << currencies[idx].getCode() << ".\n";
}

// Handles Feature 7: Update Currency Stock
void handleUpdateStockMenu(std::vector<Currency>& currencies, std::vector<Counter>& counters) {
    size_t idx = selectCurrencyIndex(currencies);
    std::cout << "\n1. Add Base Cash (INR)\n";
    std::cout << "2. Add Foreign Currency Stock (" << currencies[idx].getCode() << ")\n";
    int choice = readValidatedInt("Enter choice (1-2): ");
    if (choice == 1) {
        double amount = readValidatedPositiveDouble("Enter INR amount to add: ");
        counters[idx].addBaseCash(amount);
        std::cout << "Base INR cash updated successfully.\n";
    } else if (choice == 2) {
        double amount = readValidatedPositiveDouble("Enter " + currencies[idx].getCode() + " amount to add: ");
        counters[idx].addForeignStock(amount);
        std::cout << "Foreign currency stock updated successfully.\n";
    } else {
        throw std::invalid_argument("Invalid stock update selection.");
    }
}

// Main application menu loop
void runMenu(std::vector<Currency>& currencies, std::vector<Counter>& counters) {
    bool running = true;
    while (running) {
        std::cout << "\n========================================\n";
        std::cout << "     CURRENCY EXCHANGE COUNTER LEDGER\n";
        std::cout << "========================================\n\n";
        std::cout << "1. Display Available Currencies\n";
        std::cout << "2. Display Counter Cash Balances\n";
        std::cout << "3. Exchange Currency\n";
        std::cout << "4. View Transaction Ledger\n";
        std::cout << "5. View Current Exchange Rates\n";
        std::cout << "6. Update Exchange Rate\n";
        std::cout << "7. Update Currency Stock\n";
        std::cout << "8. View Transaction Summary\n";
        std::cout << "9. Exit\n\n";

        try {
            int choice = readValidatedInt("Enter Your Choice: ");
            switch (choice) {
                case 1:
                    displayAvailableCurrencies(currencies);
                    break;
                case 2:
                    displayAllCounterBalances(currencies, counters);
                    break;
                case 3:
                    handleExchangeMenu(currencies, counters);
                    break;
                case 4:
                    displayLedger(LEDGER_FILE);
                    break;
                case 5:
                    displayAllExchangeRates(currencies);
                    break;
                case 6:
                    handleUpdateRateMenu(currencies);
                    break;
                case 7:
                    handleUpdateStockMenu(currencies, counters);
                    break;
                case 8:
                    displayTransactionSummary(LEDGER_FILE);
                    break;
                case 9:
                    std::cout << "Exiting safely. Transaction history preserved in " << LEDGER_FILE << ".\n";
                    running = false;
                    break;
                default:
                    std::cout << "Invalid choice. Please enter a number between 1 and 9.\n";
                    break;
            }
        } catch (const std::exception& ex) {
            if (std::cin.eof()) {
                std::cout << "\nInput ended. Exiting safely.\n";
                running = false;
                continue;
            }
            std::cerr << "Error: " << ex.what() << "\n";
        }
    }
}
