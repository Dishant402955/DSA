
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> dp(n, 0);
        int ans = 0;

        // Count normal pyramids (bottom to top)
        for (int i = m - 1; i >= 0; i--) {
            vector<int> curr(n, 0);

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    curr[j] = 1;

                    if (i < m - 1 && j > 0 && j < n - 1) {

                        curr[j] += min({dp[j - 1], dp[j], dp[j + 1]});
                    }

                    ans += curr[j] - 1;
                }
            }

            dp = curr;
        }

        // Count inverse pyramids (top to bottom)
        fill(dp.begin(), dp.end(), 0);

        for (int i = 0; i < m; i++) {
            vector<int> curr(n, 0);

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    curr[j] = 1;

                    if (i > 0 && j > 0 && j < n - 1) {

                        curr[j] += min({dp[j - 1], dp[j], dp[j + 1]});
                    }

                    ans += curr[j] - 1;
                }
            }

            dp = curr;
        }

        return ans;
    }
};
