class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);

        L[1] = 2;
        int ans = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            } else {
                L[i] = 2;
            }
            ans = max(ans, L[i]);
        }

        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            } else {
                R[i] = 2;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (i > 0) ans = max(ans, L[i - 1] + 1);
            if (i < n - 1) ans = max(ans, R[i + 1] + 1);

            if (i > 0 && i < n - 1 && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;
                int leftLen = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
                int rightLen = (i <= n - 3 && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};