class Solution {
public:
    int rob(vector<int>& nums) {
        vector<int> maxProfit(nums.size() + 3);
        for (int i = nums.size() - 1; i >= 0; --i) {
            maxProfit[i] = max(maxProfit[i + 1], nums[i] + maxProfit[i + 2]);
        }
        return maxProfit[0];
    }
};
