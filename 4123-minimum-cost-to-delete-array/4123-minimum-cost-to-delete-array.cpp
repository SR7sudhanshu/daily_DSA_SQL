class Solution {
public:
    long long minCost(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return (long long)nums[0] + nums[n - 1];

        int cnt = 0;
        for (int i = 1; i < n - 1; i++) cnt += (nums[i] < 0);

        if (cnt % 2 == 0) {
            long long sum = 0;
            for (int i = 1; i < n - 1; i++) {
                if (nums[i] < 0) sum += nums[i];
            }
            return sum + nums[0] + nums[n - 1];
        }

        vector<int> pre(n, INT_MAX), suff(n, INT_MAX);

        int p = INT_MAX;
        for (int i = 1; i < n - 1; i++) {
            if (nums[i] >= 0) {
                p = min(p, nums[i]);
            }
            pre[i] = p;
        }

        p = INT_MAX;
        for (int i = n - 2; i >= 1; i--) {
            if (nums[i] >= 0) {
                p = min(p, nums[i]);
            }
            suff[i] = p;
        }

        long long sum = 0;
        int mini = n + 1;
        int maxi = -1;
        for (int i = 1; i < n - 1; i++) {
            if (nums[i] < 0) {
                sum += nums[i];
                mini = min(mini, i);
                maxi = max(maxi, i);
            }
        }

        long long finalans = LLONG_MAX;
        long long t = nums[0] + nums[ n - 1];

        for(int i = 1; i < n - 1; i++) {
            if(nums[i] >= 0) continue;
        // if (pre[mini] != INT_MAX && (long long)pre[mini] + nums[mini] < 0) {
            finalans = min(finalans, sum + pre[i] + t);
            finalans = min(finalans, sum - nums[i] + t);
        // } else {
        //     finalans = min(finalans, sum - nums[mini]);
        // }

        // if (suff[maxi] != INT_MAX && (long long)suff[maxi] + nums[maxi] < 0) {
            finalans = min(finalans, sum + suff[i] + t);
            finalans = min(finalans, sum - nums[i] + t);
        // } else {
        //     finalans = min(finalans, sum - nums[maxi]);
        // }
        }

        return finalans;
    }
};