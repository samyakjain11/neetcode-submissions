class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // imagine as backtracking / recursive, then we can memoize

        vector<int> maxLengthSoFar(nums.size() + 1);
        int dynamicMax = 1;
        for (int i = nums.size() - 1; i >= 0; --i) {
            int maxSeenSoFar = 1;
            for (int j = i + 1; j < nums.size(); ++j) {
                // if j was the last taken, then what would be the size?
                if (nums[i] < nums[j]) {
                    maxSeenSoFar = max(maxSeenSoFar, 1 + maxLengthSoFar[j]);
                }
            }
            maxLengthSoFar[i] = maxSeenSoFar;
            dynamicMax = max(dynamicMax, maxSeenSoFar);
        }
        return dynamicMax;
    }

private:
    int longestIncreasingSoFar(const vector<int>& nums, int startIndex, int frontEle) {
        // if (startIndex >= nums.size()) return 0;
        int skipResult = longestIncreasingSoFar(nums, startIndex + 1, frontEle);
        if (nums[startIndex] > frontEle) {
            return max(skipResult, 1 + longestIncreasingSoFar(nums, startIndex + 1, nums[startIndex]));
        }
        return skipResult;
    } 
};
