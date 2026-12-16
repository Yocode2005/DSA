class Solution {
public:
    bool checkPossible(string &str1, string &str2) {
        if(str1.size() != str2.size() + 1) return false;

        int first = 0;
        int second = 0;

        while(first < str1.size() && second < str2.size()) {
            if(str1[first] == str2[second]) {
                first++;
                second++;
            }
            else {
                first++;
            }
        }

        return second == str2.size();
    }

    int longestStrChain(vector<string>& words) {
        int n = words.size();

        sort(words.begin(), words.end(), [](string &a, string &b) {
            return a.size() < b.size();
        });

        vector<int> dp(n, 1);

        int maxi = 1;

        for(int i = 0; i < n; i++) {
            for(int prev = 0; prev < i; prev++) {

                if(checkPossible(words[i], words[prev]) &&
                   1 + dp[prev] > dp[i]) {

                    dp[i] = 1 + dp[prev];
                }
            }

            if(dp[i] > maxi) {
                maxi = dp[i];
            }
        }

        return maxi;
    }
};
