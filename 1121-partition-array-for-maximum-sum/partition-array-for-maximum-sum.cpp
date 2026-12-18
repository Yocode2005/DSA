class Solution {
public:
    int n;
    int solve(int idx,vector<int>& arr, int k, vector<int>& dp){
        if(idx == n) return 0;
        if(dp[idx] != -1) return dp[idx];
        int len = 0;
        int maxi = INT_MIN;
        int maxAns = INT_MIN;
        for(int j = idx;j< min(idx+k,n);j++){
            len++;
            maxi = max(maxi,arr[j]);
            int sum = len*maxi + solve(j+1,arr,k,dp);
            maxAns = max(maxAns,sum);
        }
        return dp[idx] =  maxAns;
    }
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
         n = arr.size();
         vector<int>dp(n,-1);
        return solve(0,arr,k,dp);
    }
};