class Solution {
public:
    int maxProfit(vector<int>& prices) {
        // for each i, we want to store the minimum seen so far
        vector<int> minSeenSoFar(prices.size());
        int minPrice = numeric_limits<int>::max();
        int maxProfit = 0;
        for (size_t i = 0; i < prices.size(); ++i) {
            minPrice = min(prices[i], minPrice);
            minSeenSoFar[i] = minPrice;
            maxProfit = max(prices[i] - minSeenSoFar[i], maxProfit);
        }

        return maxProfit;
    }
};
