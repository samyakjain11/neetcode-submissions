class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        // return subProblem(s, 0, wordDict);
        vector<bool> isValidWordBreak(s.size() + 1);
        isValidWordBreak[s.size()] = true;
        for (int i = s.size() - 1; i >= 0; --i) {
            for (const auto word : wordDict) {
                if (s.substr(i, word.size()) == word && isValidWordBreak[i + word.size()]) {
                    isValidWordBreak[i] = true;
                }
            }
        }
        return isValidWordBreak[0];
    }

private:
    bool subProblem(const string& s, const int startIndex, const vector<string>& wordDict) {
        if (startIndex == s.size()) return true;
        for (const auto word : wordDict) {
            if (s.substr(startIndex, word.size()) == word) {
                const bool store = subProblem(s, startIndex + word.size(), wordDict);
                if (store) return true;
            }
        }
        return false;
    }
};
