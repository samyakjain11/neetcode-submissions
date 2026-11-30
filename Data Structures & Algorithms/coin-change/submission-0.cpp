class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> minCoins(amount + 1);
        for (int remAmount = 1; remAmount <= amount; ++remAmount) {
            int minComboFound = numeric_limits<int>::max();
            for (const int curCoin : coins) {
                if (remAmount - curCoin >= 0) {
                    int subRes = minCoins[remAmount - curCoin]; 
                    if (subRes != -1) {
                        minComboFound = min(subRes + 1, minComboFound);
                    }
                }  
            }
            if (minComboFound == numeric_limits<int>::max()) {
                minCoins[remAmount] = -1;
            } else {
                minCoins[remAmount] = minComboFound;
            }
        }

        return minCoins[amount];
    }
};