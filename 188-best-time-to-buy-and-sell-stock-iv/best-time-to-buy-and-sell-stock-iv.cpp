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
            int take = -prices[idx] +
                       solve(idx + 1, 0, cap, prices, dp);

            int notTake = solve(idx + 1, 1, cap, prices, dp);

            profit = max(take, notTake);
        }
        else {
            int sell = prices[idx] +
                       solve(idx + 1, 1, cap - 1, prices, dp);

            int notSell = solve(idx + 1, 0, cap, prices, dp);

            profit = max(sell, notSell);
        }

        return dp[idx][buy][cap] = profit;
    }

    int maxProfit(int k, vector<int>& prices) {
        n = prices.size();

        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(2, vector<int>(k + 1, -1))
        );

        return solve(0, 1, k, prices, dp);
    }
};