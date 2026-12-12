class Solution {
    vector<int> parent, size;
    unordered_map<string, int> existingEmailMappingToAccount;

    int find(int n1) {
        int res = n1;
        while (res != parent[res]) {
            parent[res] = parent[parent[res]];
            res = parent[res];
        }
        return res;
    }

    int unite(int n1, int n2) {
        int p1 = find(n1);
        int p2 = find(n2);
        if (p1 == p2) return 0;

        else if (size[p1] > size[p2]) {
            size[p1] += size[p2];
            parent[p2] = p1;
        } else {
            size[p2] += size[p1];
            parent[p1] = p2;
        }
        return true;
    }

public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        vector<vector<string>> finalRes;

        for (int i = 0; i < accounts.size(); i++) {

            std::string curName = accounts[i][0];
            parent.push_back(i);
            size.push_back(1);

            for (int emailIdIndex = 1; emailIdIndex < accounts[i].size(); emailIdIndex++) {
                std::string curEmail = accounts[i][emailIdIndex];
                auto it = existingEmailMappingToAccount.find(curEmail);
                if (it == existingEmailMappingToAccount.end()) {
                    existingEmailMappingToAccount[curEmail] = i;
                } else {
                    int nodeToMerge = it->second;
                    unite(nodeToMerge, i);
                }
            }
        }

        unordered_map<int, vector<string>> emailsByRoot;
        for (const auto& [email, accountIndex] : existingEmailMappingToAccount) {
            int root = find(accountIndex);
            emailsByRoot[root].push_back(email);
        }

        for (auto& [root, emails] : emailsByRoot) {
            sort(emails.begin(), emails.end());
            vector<string> curAccount;
            curAccount.push_back(accounts[root][0]);

            for (const auto& email : emails) {
                curAccount.push_back(email);
            }
            finalRes.push_back(curAccount);
        }

        return finalRes;

    }
};