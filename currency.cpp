#include <iomanip>
#include <iostream>
#include <string>

class Counter;

class Currency {
private:
    std::string name;
    std::string code;
    double marketRate;  // Base currency (INR) per 1 unit of foreign currency
    double buySpread;   // e.g., 0.02 for 2%
    double sellSpread;  // e.g., 0.02 for 2%

public:
    // Default constructor
    Currency()
        : name("US Dollar"), code("USD"), marketRate(85.0), buySpread(0.02), sellSpread(0.02) {}

    // Parameterized constructor with validation
    Currency(const std::string& currencyName,
             const std::string& currencyCode,
             double rate,
             double buyingSpread = 0.02,
             double sellingSpread = 0.02)
        : name(currencyName),
          code(currencyCode),
          marketRate(rate),
          buySpread(buyingSpread),
          sellSpread(sellingSpread) {
        validateCurrencyInfo(name, code);
        validateExchangeRate(marketRate);
        validateSpread(buySpread);
        validateSpread(sellSpread);
    }

    // Friend function declaration: grants access to private rate and spread members
    friend bool exchange(Currency& currency, Counter& counter, double amount);

    std::string getName() const { return name; }
    std::string getCode() const { return code; }

    // Updates the market exchange rate after validation
    void updateMarketRate(double newRate) {
        validateExchangeRate(newRate);
        marketRate = newRate;
    }

    // Displays currency name, code, and market rate without exposing raw rate variables directly
    void displayInfo() const {
        std::cout << std::left << std::setw(18) << name
                  << std::setw(8) << code
                  << "1 " << code << " = " << std::fixed << std::setprecision(2)
                  << marketRate << " INR\n";
    }

    // Displays market, buying, and selling rates
    void displayRates() const {
        double buyRate = calculateBuyingRate(marketRate, buySpread);
        double sellRate = calculateSellingRate(marketRate, sellSpread);
        std::cout << std::left << std::setw(8) << code
                  << "Market: " << std::setw(10) << std::fixed << std::setprecision(2) << marketRate
                  << "Buy: " << std::setw(10) << buyRate
                  << "Sell: " << std::setw(10) << sellRate
                  << "(Spread: " << std::setprecision(1) << (buySpread * 100.0) << "% / "
                  << (sellSpread * 100.0) << "%)\n";
    }
};
