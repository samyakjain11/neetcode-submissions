class Solution {
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        vector<int> parents(n);
        vector<int> rank(n);

        for (int i = 0; i < n; ++i) {
            parents[i] = i;
            rank[i] = 1;
        }
        int finalRes = n;

        for (const auto& edge : edges) {
            const int n1 = edge[0];
            const int n2 = edge[1];
            finalRes -= unionHelper(n1, n2, parents, rank);
        }

        return finalRes;
    }

private:
    int find(int node, vector<int>& parents) {
        int result = node;
        while (result != parents[result]) {
            result = parents[result];
            parents[result] = parents[parents[result]];
        }
        return result;
    }

    int unionHelper(int node1, int node2, vector<int>& parents, vector<int>& rank) {
        int p1 = find(node1, parents);
        int p2 = find(node2, parents);

        if (p1 == p2) return 0;
        else if (rank[p1] >= rank[p2]) {
            rank[p1] += rank[p2];
            parents[p2] = p1;
        } else {
            rank[p2] += rank[p1];
            parents[p1] = p2;
        }
        return 1;
    }
};
