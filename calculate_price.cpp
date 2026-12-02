// Calculates the counter's buying rate: Market Rate * (1 - Spread)
double calculateBuyingRate(double marketRate, double buySpread) {
    return marketRate * (1.0 - buySpread);
}

// Calculates the counter's selling rate: Market Rate * (1 + Spread)
double calculateSellingRate(double marketRate, double sellSpread) {
    return marketRate * (1.0 + sellSpread);
}

// Calculates the total INR amount for a given foreign currency quantity and applied rate.
double calculateTotalINR(double foreignAmount, double appliedRate) {
    return foreignAmount * appliedRate;
}
