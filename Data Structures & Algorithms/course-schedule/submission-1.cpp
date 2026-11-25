class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> indegrees(numCourses);
        vector<vector<int>> adjList(numCourses);
        queue<int> pendingTraversal;

        for(const auto& preReq : prerequisites) {
            const int from = preReq[1];
            const int to = preReq[0];

            adjList[from].emplace_back(to);
            ++indegrees[to];
        }

        for (int curNode = 0; curNode < numCourses; ++curNode) {
            if (indegrees[curNode] == 0) pendingTraversal.push(curNode);
        }

        int numCoursesSeen = 0;
        while (!pendingTraversal.empty()) {
            const int topNode = pendingTraversal.front();
            pendingTraversal.pop();

            for (const int neighbor : adjList[topNode]) {
                if(--indegrees[neighbor] == 0) pendingTraversal.push(neighbor);
            }
            ++numCoursesSeen;
        }

        return numCoursesSeen == numCourses;
    }
};