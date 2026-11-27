class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        std::sort(nums.begin(), nums.end()); // n log(n)
        vector<vector<int>> finalAnswer;
        vector<int> buildingBuffer;
        buildingBuffer.reserve(nums.size());
        int startIndex = 0;

        backtrack(nums, finalAnswer, buildingBuffer, startIndex);
        return finalAnswer;
    }
private:
    void backtrack(const vector<int>& nums, vector<vector<int>>& finalAnswer, vector<int>& buildingBuffer, int startIndex/*more params coming*/) {
        if (startIndex >= nums.size()) {
            finalAnswer.push_back(buildingBuffer);
            return;
        }

        // take
        buildingBuffer.push_back(nums[startIndex]);
        backtrack(nums, finalAnswer, buildingBuffer, startIndex + 1);


        // skip, we should make sure that we handle duplicates? so if we skip this one, we should also skip the next x that are hte same number
        buildingBuffer.pop_back();
        int findIndex = startIndex;
        while (findIndex < nums.size() && nums[findIndex] == nums[startIndex]) ++findIndex;
        backtrack(nums, finalAnswer, buildingBuffer, findIndex);
    }
};
