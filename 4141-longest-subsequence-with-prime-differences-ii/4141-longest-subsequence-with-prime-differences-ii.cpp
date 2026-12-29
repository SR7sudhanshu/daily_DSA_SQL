class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        int maxi = *max_element(nums.begin(), nums.end());
        vector<int>p(maxi + 2, 1);
        p[0] = 0;
        p[1] = 0;
        for(int i = 2; i*i <= maxi; i++) {
            if(p[i]) {
                for(int j = i*i; j <= maxi; j += i) {
                    p[j] = 0;
                }
            }
        }
        int n = nums.size();
        vector<int>dp(n, 0);
        dp[0] = 1;
        for(int i = 1; i < n; i++) {
            dp[i] = 1;
            for(int j = i; j >= 0; j--) {
                int diff = abs(nums[i] - nums[j]);
                if(p[diff]) {
                    //take
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
        }
        int ans = 0;
        for(int i = 0; i < n; i++) ans = max(ans, dp[i]);
        return ans;
    }
};