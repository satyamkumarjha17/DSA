class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        auto solve = [&](vector<vector<int>>& g) {
            vector<vector<int>> dp(m, vector<int>(n, 0));
            int count = 0;

            for (int i = m - 1; i >= 0; i--) {
                for (int j = 0; j < n; j++) {
                    if (g[i][j] == 1) {
                        dp[i][j] = 1;

                        if (i + 1 < m && j > 0 && j + 1 < n) {
                            dp[i][j] += min({
                                dp[i + 1][j - 1],
                                dp[i + 1][j],
                                dp[i + 1][j + 1]
                            });
                        }

                        count += dp[i][j] - 1;
                    }
                }
            }

            return count;
        };

        int ans = solve(grid);

        reverse(grid.begin(), grid.end());

        ans += solve(grid);

        return ans;
    }
};