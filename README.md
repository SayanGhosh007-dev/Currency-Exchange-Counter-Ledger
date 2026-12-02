# Currency Exchange Counter Ledger (C++)

## Problem Statement

A console-based currency exchange counter management system in C++ where two classes, `Currency` and `Counter`, maintain private exchange rates, spreads, and cash balances. A shared `friend` function `exchange(Currency&, Counter&, double amount)` accesses the private members of both classes to perform currency conversions, apply buying/selling spreads, validate cash and stock availability, and record every successful or failed transaction attempt in `transaction_ledger.txt`.

## Project Objectives

1. **Friend Functions across two classes**: `exchange()` is declared as a `friend` in both `Currency` and `Counter`.
2. **File Handling**: Persistent transaction logging in `transaction_ledger.txt` using `std::ofstream` and `std::ifstream`.
3. **Classes and Objects**: `Currency` and `Counter` model real-world entities.
4. **Constructors**: Default and parameterized constructors initialize and validate object state.
5. **Exception Handling**: `try`, `throw`, and `catch` handle invalid inputs, insufficient balances, and file I/O errors.
6. **Encapsulation**: All exchange rates, spreads, and cash balances are `private`.
7. **Modular Programming**: Organized into focused `.cpp` modules without `.h`/`.hpp` header files.

## OOP Concepts Implemented

- **Encapsulation**: `Currency` hides `marketRate`, `buySpread`, and `sellSpread`; `Counter` hides `baseCashINR` and `foreignStock`. Neither class exposes raw setters/getters for these sensitive fields.
- **Friend Function**: `exchange(Currency&, Counter&, double amount)` is the central bridge between `Currency` and `Counter`. Using a `friend` function avoids making private financial data `public`, preserving encapsulation while allowing atomic, coordinated updates across both classes.
- **Constructors & Validation**: Parameterized constructors validate currency codes, rates, spreads, and initial balances at object creation.
- **Exception Handling**: Standard exceptions (`std::invalid_argument`, `std::runtime_error`, `std::out_of_range`) ensure failed transactions never modify counter balances.

## Features

1. **Display Available Currencies** — Lists supported currencies, codes, and market rates.
2. **Display Counter Cash Balances** — Shows available INR cash and foreign currency stock.
3. **Exchange Currency** — Supports BUY (negative signed amount) and SELL (positive signed amount) with spread calculation, two-decimal currency quantities and INR settlement, balance validation, and ledger logging.
4. **View Transaction Ledger** — Displays all historical transactions from `transaction_ledger.txt`.
5. **View Current Exchange Rates** — Shows market, buying, and selling rates with spreads.
6. **Update Exchange Rate** — Updates a currency's market rate with validation.
7. **Update Currency Stock** — Adds INR cash or foreign currency stock to a counter.
8. **View Transaction Summary** — Aggregates successful/failed transactions, reports foreign currency bought/sold separately by currency code, and totals INR exchanged.
9. **Exit** — Exits safely while preserving transaction history.

## Project Folder Structure

```text
Currency Exchange Counter Ledger/
├── main.cpp
├── currency.cpp
├── counter.cpp
├── exchange.cpp
├── calculate_price.cpp
├── ledger.cpp
├── validation.cpp
├── display.cpp
├── menu.cpp
├── transaction_ledger.txt
└── README.md
```

## Module Responsibilities

- `main.cpp`: Entry point; includes all `.cpp` modules in dependency order, initializes `Currency` and `Counter` objects, and launches the menu.
- `currency.cpp`: Defines `Currency` class with private rate/spread members, constructors, rate update, and display methods.
- `counter.cpp`: Defines `Counter` class with private `baseCashINR` and `foreignStock`, constructors, stock addition, and balance display methods.
- `exchange.cpp`: Implements `friend bool exchange(Currency&, Counter&, double amount)` to coordinate validation, spread calculation, atomic balance updates, and ledger logging.
- `calculate_price.cpp`: Computes buying rate (`Market * (1 - Spread)`), selling rate (`Market * (1 + Spread)`), and total INR.
- `ledger.cpp`: Manages `TransactionRecord`, sequential ID generation, appending to `transaction_ledger.txt`, and displaying ledger history and summary.
- `validation.cpp`: Validates numeric inputs, rates, spreads, amounts, and cash/stock availability.
- `display.cpp`: Formats and prints currencies, balances, rates, and transaction receipts.
- `menu.cpp`: Implements the interactive console menu and connects all modules.

## Buying and Selling Spreads

- **Counter Buying Rate** (counter buys foreign currency from customer):
  `Buying Rate = Market Rate * (1 - Buy Spread)`
- **Counter Selling Rate** (counter sells foreign currency to customer):
  `Selling Rate = Market Rate * (1 + Sell Spread)`

For example, with 1 USD = 85.00 INR and a 2% spread:
- Buying Rate = `85.00 * (1 - 0.02) = 83.30 INR`
- Selling Rate = `85.00 * (1 + 0.02) = 86.70 INR`

## Compilation and Execution

Compile `main.cpp` only (do not compile the included module `.cpp` files separately):

```bash
g++ -std=c++14 -Wall -Wextra -pedantic main.cpp -o currency_exchange.exe
```

Run on Windows:

```bash
currency_exchange.exe
```

Run on Linux/macOS:

```bash
./currency_exchange
```

## Testing Summary

All 12 test scenarios were executed and verified:
- Successful BUY (`100 USD` at `83.30 INR`) and SELL (`200 USD` at `86.70 INR`) transactions.
- Failed SELL (`10000 USD`) and failed BUY (`100000 USD`) due to insufficient stock/INR, confirming balances remained unchanged and failures were logged.
- Rejection of negative/zero amounts, non-numeric menu input (`abc`), and out-of-range menu choices (`99`).
- Ledger persistence and sequential IDs verified across separate program executions.
