class Solution {
public:
    bool solve(int i, int j, string &s, string &p,vector<vector<int>>&dp) {

        // Both strings are exhausted
        if (i < 0 && j < 0) return true;

        // Pattern exhausted, but string remains
        if (j < 0 && i >= 0) return false;

        // String exhausted, check whether remaining pattern has only *
        if (i < 0 && j >= 0) {
            for (int t = 0; t <= j; t++) {
                if (p[t] != '*') return false;
            }
            return true;
        }
        if(dp[i][j] != -1) return dp[i][j];
        // Characters match or pattern has ?
        if (s[i] == p[j] || p[j] == '?') {
            return dp[i][j] =  solve(i - 1, j - 1, s, p,dp);
        }

        // Pattern has *
        if (p[j] == '*') {
            return dp[i][j] =  solve(i - 1, j, s, p,dp) ||
                   solve(i, j - 1, s, p,dp);
        }

        return  dp[i][j] = false;
    }

    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();
        vector<vector<int>>dp(n,vector<int>(m,-1));
        return solve(n - 1, m - 1, s, p,dp);
    }
};