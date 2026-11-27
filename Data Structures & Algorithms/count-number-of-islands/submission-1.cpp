class Solution {
using Coordinate = pair<unsigned int, unsigned int>;
public:
    int numIslands(vector<vector<char>>& grid) {
        // classic bfs / dfs, we start traversing and marking seen / unseen
        int islandsSeen = 0;
        for (unsigned int x = 0; x < grid.size(); ++x) {
            for (unsigned int y = 0; y < grid[x].size(); ++y) {
                if (grid[x][y] == '1') {
                    bfs(grid, {x, y});
                    ++islandsSeen;
                }
            }
        }
        return islandsSeen;
    }

private:
    void bfs(vector<vector<char>>& grid, Coordinate startingPoint) {
        queue<Coordinate> pendingTraversal;
        addNeighborsToQueue(startingPoint, pendingTraversal);

        while(!pendingTraversal.empty()) {
            const auto [curX, curY] = pendingTraversal.front();
            pendingTraversal.pop();
            if (curX >= grid.size() || curY >= grid[0].size() || grid[curX][curY] != '1') continue;

            grid[curX][curY] = '0';
            addNeighborsToQueue({curX, curY}, pendingTraversal);
        }
    } 

    void addNeighborsToQueue(const Coordinate& startingPoint, queue<Coordinate>& pendingTraversal) {
        const auto& [x, y] = startingPoint;
        const auto left = Coordinate(x - 1, y);
        const auto right = Coordinate(x + 1, y);
        const auto up = Coordinate(x, y - 1);
        const auto down = Coordinate(x, y + 1);
        
        pendingTraversal.push(left);
        pendingTraversal.push(right);
        pendingTraversal.push(up);
        pendingTraversal.push(down);
    }
};
