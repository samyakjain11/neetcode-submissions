class Solution {
public:
    int numDecodings(string s) {
        vector<int> numDecodingComputed(s.size() + 1);
        numDecodingComputed[s.size()] = 1;
        for (int i = s.size() - 1; i >= 0; --i) {
            int total = 0;
            if (s[i] != '0') total += numDecodingComputed[i + 1];
            if (i + 1 < s.size() && (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6')))
                total += numDecodingComputed[i + 2];
            numDecodingComputed[i] = total;
        }

        return numDecodingComputed[0];
    }
    

private:
    int subProblem(const string& s, int i) {
        if (i == s.size()) return 1;

        int total = 0;
        if (s[i] != '0') total += subProblem(s, i + 1);
        if (i + 1 < s.size() && (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6')))
            total += subProblem(s, i + 2);
        return total;
    }
};