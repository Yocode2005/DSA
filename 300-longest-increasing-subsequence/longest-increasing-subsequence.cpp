class Solution {
public:
    int n;

    int solve(int idx, int prev_idx, vector<int>& nums,
              vector<vector<int>>& dp) {

        if (idx == n) return 0;

        // Shift prev_idx by 1
        if (dp[idx][prev_idx + 1] != -1)
            return dp[idx][prev_idx + 1];

        // Not take
        int len = solve(idx + 1, prev_idx, nums, dp);

        // Take
        if (prev_idx == -1 || nums[idx] > nums[prev_idx]) {
            len = max(len, 1 + solve(idx + 1, idx, nums, dp));
        }

        return dp[idx][prev_idx + 1] = len;
    }

    int lengthOfLIS(vector<int>& nums) {
        n = nums.size();

        vector<vector<int>> dp(n, vector<int>(n + 1, -1));

        return solve(0, -1, nums, dp);
    }
};