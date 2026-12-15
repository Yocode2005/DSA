class Solution {
public:
    int countPalindromicSubsequence(string s) {
        int n = s.length();
        int ans = 0;
        for(char ch = 'a';ch<='z';ch++){
            int first = -1;
            int last = -1;
            for(int i = 0;i<n;i++){
                if(s[i] == ch){
                    if(first == -1){
                        first = i;
                    }
                    last = i;
                }
            }
            if(first == -1 || first == last) continue;
            unordered_set<char>st;
            for(int i = first+1;i<last;i++){
                st.insert(s[i]);
            }
            ans += st.size();
        }
        return ans;
    }
};