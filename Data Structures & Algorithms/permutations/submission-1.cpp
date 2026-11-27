class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> finalAnswer;
        vector<int> buildingBuffer;
        buildingBuffer.reserve(nums.size());

        backtrack(nums, finalAnswer, buildingBuffer, 0);
        return finalAnswer;
    }

    void backtrack(vector<int>& nums, vector<vector<int>>& finalAnswer, vector<int>& buildingBuffer, int startingIndex) {
        if (startingIndex == nums.size()) {
            finalAnswer.push_back(buildingBuffer);
            return;
        }

        for (int i = startingIndex; i < nums.size(); ++i) {
            const int actualNum = nums[i];
            buildingBuffer.push_back(actualNum);
            // nums.erase(nums.begin() + i);
            const int store = nums[startingIndex];
            nums[startingIndex] = actualNum;
            nums[i] = store;
            backtrack(nums, finalAnswer, buildingBuffer, startingIndex + 1);
            buildingBuffer.pop_back();
            nums[startingIndex] = store;
            nums[i] = actualNum;
            // nums.insert(nums.begin() + i, actualNum);
        }
    }
};
