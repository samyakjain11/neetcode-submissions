class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> finalAnswer;
        vector<int> buildingBuffer;
        buildingBuffer.reserve(nums.size());

        backtrack(nums, finalAnswer, buildingBuffer);
        return finalAnswer;
    }

    void backtrack(vector<int>& nums, vector<vector<int>>& finalAnswer, vector<int>& buildingBuffer) {
        if (nums.empty()) {
            finalAnswer.push_back(buildingBuffer);
            return;
        }

        for (int i = 0; i < nums.size(); ++i) {
            const int actualNum = nums[i];
            buildingBuffer.push_back(actualNum);
            nums.erase(nums.begin() + i);
            backtrack(nums, finalAnswer, buildingBuffer);
            buildingBuffer.pop_back();
            nums.insert(nums.begin() + i, actualNum);
        }
    }
};
