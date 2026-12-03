class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // tree = no cycles
        // there are two approaches for this, either we do kahns algorithm, and check if n = the amount of nodes we processed, or we use tricolor dfs to check if we had any backwards edges
        // one additional thing, is that this is an undirected edge. i dont think we add any complexity by assuming a singular direction for these edges

        // we continue to use kahns algorithm for undirected graphs
        // 1. compute degree for each node
        // 2. a. if a node has degree == 0, its not a valid tree (unless n == 1)
        // 2. b. go through all nodes that have a degree = 1
        // 3. find their neighbors & put them on the queue to be popped next if their degree == 1, after the neighjbor being removed. make sure that you pop the neiugbor on both ends
        // 4. once queue is empty, check how many nodes were processed. if != n, return false; otherwise return true;

        vector<vector<int>> adjList(n);
        vector<int> degree(n);

        if (edges.size() != n - 1) return false;
        if (n == 1) return true;

        for (const auto& edge : edges) {
            const int node = edge[0];
            const int node2 = edge[1];

            adjList[node].push_back(node2);
            adjList[node2].push_back(node);
            ++degree[node];
            ++degree[node2];
        }

        queue<int> nodesToProcess;
        for (int curNode = 0; curNode < n; ++curNode) {
            if (degree[curNode] == 0 && n != 1) return false; // disconnected
            if (degree[curNode] == 1) nodesToProcess.push(curNode);
        }

        int numNodesProcessed = 0;
        while (!nodesToProcess.empty()) {
            int curNode = nodesToProcess.front();
            nodesToProcess.pop();
            for (const int neighbor : adjList[curNode]) {
                const auto it = std::find(adjList[neighbor].begin(), adjList[neighbor].end(), curNode);
                adjList[neighbor].erase(it);
                if (--degree[neighbor] == 1) {
                    nodesToProcess.push(neighbor);
                }
            }
            ++numNodesProcessed;
        }

        return numNodesProcessed == n;
    }
};
