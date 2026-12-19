class Solution {
public:
    int countPalindromes(string s) {
        const int MOD = 1e9 + 7;
        int n = s.size();

        vector<vector<long long>> left(10, vector<long long>(10, 0));
        vector<vector<long long>> right(10, vector<long long>(10, 0));

        vector<long long> leftCount(10, 0);
        vector<long long> rightCount(10, 0);

        // Build suffix pairs
        for (int i = n - 1; i >= 0; i--) {
            int x = s[i] - '0';

            for (int d = 0; d < 10; d++) {
                right[x][d] += rightCount[d];
            }

            rightCount[x]++;
        }

        // Reset rightCount
        fill(rightCount.begin(), rightCount.end(), 0);

        for (char ch : s) {
            rightCount[ch - '0']++;
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            int x = s[i] - '0';

            // Remove current digit from right
            rightCount[x]--;

            // Remove pairs starting at current index
            for (int d = 0; d < 10; d++) {
                right[x][d] -= rightCount[d];
            }

            // Calculate palindromic subsequences
            for (int a = 0; a < 10; a++) {
                for (int b = 0; b < 10; b++) {
                    ans = (ans + left[a][b] * right[b][a]) % MOD;
                }
            }

            // Add current digit to left pairs
            for (int d = 0; d < 10; d++) {
                left[d][x] += leftCount[d];
            }

            leftCount[x]++;
        }

        return ans;
    }
};