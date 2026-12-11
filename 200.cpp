#include <vector>

using namespace std;

class Solution {
public:
    vector<pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    void dfs(vector<vector<char>>& grid, int r, int c) {
        int n = grid.size(), m = grid[0].size();

        grid[r][c] = '0';

        for (pair<int, int> &d : dirs) {
            int newR = d.first + r;
            int newC = d.second + c;

            if (newR >= 0 && newR < n && newC >= 0 && newC < m) {
                if (grid[newR][newC] == '1') dfs(grid, newR, newC);
            }
        }
    }

    int numIslands(vector<vector<char>>& grid) {
        int n = grid.size(), m = grid[0].size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '1') {
                    // 'sink' the island
                    dfs(grid, i, j);
                    res++;
                }
            }
        }
        return res;
    }
};