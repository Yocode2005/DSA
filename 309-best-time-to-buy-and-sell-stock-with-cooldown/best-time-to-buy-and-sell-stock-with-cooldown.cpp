class Solution {
public:
    int n;

    int solve(int idx, int buy,
              vector<int>& prices,
              vector<vector<int>>& dp) {

        if (idx >= n) return 0;

        if (dp[idx][buy] != -1)
            return dp[idx][buy];

        int profit = 0;

        if (buy) {
            // Buy or skip
            int take = -prices[idx] +
                       solve(idx + 1, 0, prices, dp);

            int notTake = solve(idx + 1, 1, prices, dp);

            profit = max(take, notTake);
        }
        else {
            // Sell or skip
            int sell = prices[idx] +
                       solve(idx + 2, 1, prices, dp);

            int notSell = solve(idx + 1, 0, prices, dp);

            profit = max(sell, notSell);
        }

        return dp[idx][buy] = profit;
    }

    int maxProfit(vector<int>& prices) {
        n = prices.size();

        vector<vector<int>> dp(n, vector<int>(2, -1));

        return solve(0, 1, prices, dp);
    }
};