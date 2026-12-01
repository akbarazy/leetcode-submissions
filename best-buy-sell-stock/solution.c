int maxProfit(int* prices, int pricesSize) {
    int maxProfit = 0;
    int minPrice = prices[0];

    for (int i = 1; i < pricesSize; i++) {
        int currentProfit = prices[i] - minPrice;

        if (prices[i] < minPrice) {
            minPrice = prices[i];
        } else if (currentProfit > maxProfit) {
            maxProfit = currentProfit;
        }
    }

    return maxProfit;
}