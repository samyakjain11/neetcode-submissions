class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        vector<int> skipLast(n + 2), skipFirst(n + 2);
        for (int i = n - 2; i >= 0; --i) {
            skipLast[i] = max(skipLast[i + 1], nums[i] + skipLast[i + 2]);
        }
        for (int i = n - 1; i >= 1; --i) {
            skipFirst[i] = max(skipFirst[i + 1], nums[i] + skipFirst[i + 2]);
        }
        return max(skipLast[0], skipFirst[1]);
    }
};