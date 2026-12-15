class Solution {
public:
    int n;

    int solve(int idx, int buy, int cap,
              vector<int>& prices,
              vector<vector<vector<int>>>& dp) {

        if (idx == n || cap == 0) return 0;

        if (dp[idx][buy][cap] != -1)
            return dp[idx][buy][cap];

        int profit = 0;

        if (buy) {
            // Option 1: Buy
            int take = -prices[idx] +
                       solve(idx + 1, 0, cap, prices, dp);

            // Option 2: Skip
            int notTake = solve(idx + 1, 1, cap, prices, dp);

            profit = max(take, notTake);
        }
        else {
            // Option 1: Sell
            int sell = prices[idx] +
                       solve(idx + 1, 1, cap - 1, prices, dp);

            // Option 2: Skip
            int notSell = solve(idx + 1, 0, cap, prices, dp);

            profit = max(sell, notSell);
        }

        return dp[idx][buy][cap] = profit;
    }

    int maxProfit(vector<int>& prices) {
        n = prices.size();

        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(2, vector<int>(3, -1))
        );

        return solve(0, 1, 2, prices, dp);
    }
};