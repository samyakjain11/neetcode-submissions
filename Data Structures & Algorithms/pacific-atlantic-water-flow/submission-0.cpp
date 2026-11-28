class Solution {
    using Grid = vector<vector<int>>;
    using Visited = vector<vector<char>>;
    static constexpr array<int, 4> dx{0, 0, 1, -1};
    static constexpr array<int, 4> dy{1, -1, 0, 0};

public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        const int m = heights.size(), n = heights[0].size();
        vector<pair<int, int>> pacificSources, atlanticSources;
        for (int i = 0; i < m; ++i) {
            pacificSources.emplace_back(i, 0);
            atlanticSources.emplace_back(i, n - 1);
        }
        for (int j = 0; j < n; ++j) {
            pacificSources.emplace_back(0, j);
            atlanticSources.emplace_back(m - 1, j);
        }

        const Visited pacific = multiSourceBfs(heights, pacificSources);
        const Visited atlantic = multiSourceBfs(heights, atlanticSources);

        vector<vector<int>> result;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                if (pacific[i][j] && atlantic[i][j]) result.push_back({i, j});
        return result;
    }

private:
    Visited multiSourceBfs(const Grid& heights, const vector<pair<int, int>>& sources) {
        const int m = heights.size(), n = heights[0].size();
        Visited visited(m, vector<char>(n, 0));
        queue<pair<int, int>> pending;
        for (const auto& [x, y] : sources) {
            if (!visited[x][y]) {
                visited[x][y] = 1;   // mark on push, not pop
                pending.emplace(x, y);
            }
        }

        while (!pending.empty()) {
            const auto [x, y] = pending.front();
            pending.pop();
            for (int d = 0; d < 4; ++d) {
                const int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || ny < 0 || nx >= m || ny >= n) continue;
                if (visited[nx][ny] || heights[nx][ny] < heights[x][y]) continue; // uphill or equal only
                visited[nx][ny] = 1;
                pending.emplace(nx, ny);
            }
        }
        return visited;
    }
};