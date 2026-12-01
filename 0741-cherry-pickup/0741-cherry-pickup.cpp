
class Solution {
public:
    int n;
    int dp[51][51][51];

    int solve(vector<vector<int>>& grid,
              int r1, int c1, int r2) {

        int c2 = r1 + c1 - r2;

        // Out of bounds
        if (r1 >= n || c1 >= n ||
            r2 >= n || c2 >= n) {
            return -1000000000;
        }

        // Thorn cell
        if (grid[r1][c1] == -1 ||
            grid[r2][c2] == -1) {
            return -1000000000;
        }

        // Destination reached
        if (r1 == n - 1 && c1 == n - 1) {
            return grid[r1][c1];
        }

        // Already calculated
        if (dp[r1][c1][r2] != -1) {
            return dp[r1][c1][r2];
        }

        int cherries = grid[r1][c1];

        // If both are at different cells
        if (r1 != r2 || c1 != c2) {
            cherries += grid[r2][c2];
        }

        // Four possible combinations of moves
        int best = max({
            solve(grid, r1 + 1, c1, r2 + 1),
            solve(grid, r1 + 1, c1, r2),
            solve(grid, r1, c1 + 1, r2 + 1),
            solve(grid, r1, c1 + 1, r2)
        });

        return dp[r1][c1][r2] = cherries + best;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        n = grid.size();

        memset(dp, -1, sizeof(dp));

        int ans = solve(grid, 0, 0, 0);

        return max(0, ans);
    }
};
