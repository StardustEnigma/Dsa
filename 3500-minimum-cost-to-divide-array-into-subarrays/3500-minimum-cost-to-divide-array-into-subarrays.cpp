class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        
        long long totalCost = prefCost[n];
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;
        
        for (int l = n - 1; l >= 0; --l) {
            long long suffixCost = totalCost - prefCost[l];
            long long shiftPenalty = (long long)k * suffixCost;
            
            for (int r = l; r < n; ++r) {
                long long subCost = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l]);
                dp[l] = min(dp[l], subCost + shiftPenalty + dp[r + 1]);
            }
        }
        
        return dp[0];
    }
};