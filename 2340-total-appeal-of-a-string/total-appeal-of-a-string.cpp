
class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();

        vector<int> last(26, -1);

        long long curr = 0;
        long long ans = 0;

        for (int i = 0; i < n; i++) {

            int ch = s[i] - 'a';

            // Contribution of current character
            curr += i - last[ch];

            // Update last occurrence
            last[ch] = i;

            // Add appeal of all substrings ending at i
            ans += curr;
        }

        return ans;
    }
};