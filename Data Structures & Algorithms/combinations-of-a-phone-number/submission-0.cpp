class Solution {
    static constexpr array<string_view, 8> digitStringMapper = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> finalAnswer;
        string curBuffer;
        backtrack(digits, finalAnswer, curBuffer, 0);
        return finalAnswer;
    }

private:
    void backtrack(const string& digits, vector<string>& finalAnswer, string& curBuffer, int index) {
        if (index == digits.size()) {
            finalAnswer.push_back(curBuffer);
            return;
        }
        char curChar = digits[index];
        string_view possibleOptions = digitStringMapper[curChar - '2'];
        for (const auto option : possibleOptions) {
            curBuffer += option;
            backtrack(digits, finalAnswer, curBuffer, index + 1);
            curBuffer.pop_back();
        }

    }
};
