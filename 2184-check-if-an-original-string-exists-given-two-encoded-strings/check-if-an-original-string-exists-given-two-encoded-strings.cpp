class Solution {
public:
    int dp[41][41][2001];

    bool solve(int i, int j, int diff, string &s1, string &s2) {

        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        int offset = 1000;

        if (dp[i][j][diff + offset] != -1) {
            return dp[i][j][diff + offset];
        }

        bool ans = false;

        // Case 1: Current character in s1 is a digit
        if (i < s1.size() && isdigit(s1[i])) {

            int num = 0;

            for (int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                ans |= solve(k + 1, j, diff + num, s1, s2);
            }
        }

        // Case 2: Current character in s2 is a digit
        if (j < s2.size() && isdigit(s2[j])) {

            int num = 0;

            for (int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                ans |= solve(i, k + 1, diff - num, s1, s2);
            }
        }

        // Case 3: s1 has unmatched characters
        else if (diff > 0 && j < s2.size() && !isdigit(s2[j])) {

            ans |= solve(i, j + 1, diff - 1, s1, s2);
        }

        // Case 4: s2 has unmatched characters
        if (diff < 0 && i < s1.size() && !isdigit(s1[i])) {

            ans |= solve(i + 1, j, diff + 1, s1, s2);
        }

        // Case 5: Both current characters are letters
        if (diff == 0 && i < s1.size() && j < s2.size() &&
            !isdigit(s1[i]) && !isdigit(s2[j])) {

            if (s1[i] == s2[j]) {
                ans |= solve(i + 1, j + 1, diff, s1, s2);
            }
        }

        return dp[i][j][diff + offset] = ans;
    }

    bool possiblyEquals(string s1, string s2) {

        memset(dp, -1, sizeof(dp));

        return solve(0, 0, 0, s1, s2);
    }
};