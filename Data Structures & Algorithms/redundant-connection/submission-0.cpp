class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<int> parent(n);
        vector<int> size(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }

        for (const auto& edge : edges) {
            int n1 = edge[0];
            int n2 = edge[1];

            if (!unite(n1, n2, parent, size)) {
                return edge;
            }
        }

        return {};

    }

    int find(int n1, vector<int>& parent) {
        int res = n1;
        while (parent[res] != res) {
            parent[res] = parent[parent[res]];
            res = parent[res];
        }
        return res;
    }

    bool unite(int n1, int n2, vector<int>& parent, vector<int>& size) {
        int p1 = find(n1, parent);
        int p2 = find(n2, parent);

        if (p1 == p2) return false;
        else if (size[p1] > size[p2]) {
            size[p1] += size[p2];
            parent[p2] = p1;
        } else {
            size[p2] += size[p1];
            parent[p1] = p2;
        }
        return true;
    }
};
