class Solution {
public:
vector<int>nxt, prev;
vector<vector<int>>on, op, zn, zp;
    void prevsm(vector<int>&nums) {
        stack<int>st;

        for(int i = 0; i < nums.size(); i++) {
            while(!st.empty() && nums[st.top()] >= nums[i]) {
                auto t = st.top();
                st.pop();
                nxt[t] = i;
            }

            if(!st.empty()) {
                prev[i] = st.top();
            }
            st.push(i);
        }

        return;
    }
    void forw(vector<int>&nums) {
        for(int j = 0; j < 32; j++) {
            int lo = -1, lz = -1;
            for(int i = 0; i < nums.size(); i++) {
                    if(nums[i] & (1 << j)) {
                        lo = i;
                    }
                    else {
                        lz = i;
                    }

                    op[i][j] = lo;
                    zp[i][j] = lz;
            }
        }
    }
    void back(vector<int>&nums) {
        int n = nums.size();
        for(int j = 0; j < 32; j++) {
            int lo = n, lz = n;
            for(int i = nums.size() - 1; i >= 0; i--) {
                    if(nums[i] & (1 << j)) {
                        lo = i;
                    }
                    else {
                        lz = i;
                    }

                    on[i][j] = lo;
                    zn[i][j] = lz;
            }
        }
    }
    long long countConsistent(vector<int>& nums) {
        int n = nums.size();
        nxt = vector<int>(n, n);
        prev = vector<int>(n, -1);
        on = vector<vector<int>>(n, vector<int>(32, n));
        op = vector<vector<int>>(n, vector<int>(32, -1)); 
        zn = vector<vector<int>>(n, vector<int>(32, n));
        zp = vector<vector<int>>(n, vector<int>(32, -1));

        prevsm(nums);

        forw(nums);
        back(nums);

        long long count = 0;

        for(int i = 0; i < n; i++) {
            int l = prev[i]+1;
            int r = nxt[i]-1;

            for(int j = 0; j < 32; j++) {
                int reqbit = nums[i] & (1 << j);
                if(reqbit != 0) {
                    int nxtz = zn[i][j];
                    int pvz = zp[i][j];

                    l = max(l, pvz+1);
                    r = min(r, nxtz-1);
                }

            }
            count += 1LL * (i - l + 1) * (r - i + 1);
        }

        return count;
    }
};