class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        int total = 1 << n;

        // Store prerequisites of every node
        vector<int> need(n, 0);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            need[v] |= (1 << u);
        }

        // DP array
        vector<int> dp(total, -1);

        dp[0] = 0;

        // Iterate through all masks
        for (int mask = 0; mask < total; mask++) {

            // Skip unreachable states
            if (dp[mask] == -1)
                continue;

            // Current position
            int position = __builtin_popcount(mask) + 1;

            // Try selecting every node
            for (int i = 0; i < n; i++) {

                // Already processed
                if (mask & (1 << i))
                    continue;

                // Prerequisites not completed
                if ((mask & need[i]) != need[i])
                    continue;

                // Select node i
                int nextMask = mask | (1 << i);

                int profit = dp[mask] + score[i] * position;

                dp[nextMask] = max(dp[nextMask], profit);
            }
        }

        return dp[total - 1];
    }
};