class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adjList(numCourses);
        vector<int> indegrees(numCourses);
        // must process graph,

        for (const auto& edge : prerequisites) {
            const int from = edge[1];
            const int to = edge[0];

            adjList[from].emplace_back(to);
            ++indegrees[to];
        }

        queue<int> pendingTraversal;
        for (int i = 0; i < numCourses; ++i) {
            if (indegrees[i] == 0) {
                pendingTraversal.push(i);
            }
        }

        vector<int> validOrdering;
        validOrdering.reserve(numCourses);
        while (!pendingTraversal.empty()) {
            const int currentCourse = pendingTraversal.front();
            pendingTraversal.pop();

            validOrdering.emplace_back(currentCourse);
            for (const int neighbor : adjList[currentCourse]) {
                if (--indegrees[neighbor] == 0) {
                    pendingTraversal.push(neighbor);
                }
            }
        }

        return validOrdering.size() == numCourses ? validOrdering : vector<int>();
    }
};
