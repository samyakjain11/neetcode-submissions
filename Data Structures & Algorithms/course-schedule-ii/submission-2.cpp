class Solution {
public:
    enum class NodeState {
        Unvisited, // 0
        Visiting,//1
        Visited//2
    };
    

    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<NodeState> nodeStates(numCourses);

        vector<vector<int>> adjList(numCourses);
        for (const auto& edge : prerequisites) {
            const int from = edge[1];
            const int to = edge[0];
            
            adjList[from].push_back(to);
        }

        vector<int> currentOrder;

        for (int currentNode = 0; currentNode < numCourses; ++currentNode) {
            const bool res = dfs(currentNode, nodeStates, currentOrder, adjList);
            if (!res) return {};
        }

        std::reverse(currentOrder.begin(), currentOrder.end());
        return currentOrder;
    }
private:
    bool dfs(const int currentNode, vector<NodeState>& nodeStates, vector<int>& currentOrder, const vector<vector<int>>& adjList) {
        if (nodeStates[currentNode] == NodeState::Visiting) {
            return false;
        } else if (nodeStates[currentNode] == NodeState::Unvisited) {
            nodeStates[currentNode] = NodeState::Visiting;
            for (const int neighbor : adjList[currentNode]) {
                if(!dfs(neighbor, nodeStates, currentOrder, adjList)) {
                    return false;
                }
            }
            nodeStates[currentNode] = NodeState::Visited;
            currentOrder.push_back(currentNode);
        }
        
        return true;
    }
};
