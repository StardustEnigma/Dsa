class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        return sumSubarrayMaxs(nums, n) - sumSubarrayMins(nums, n);
    }

private:
    long long sumSubarrayMins(const vector<int>& nums, int n) {
        vector<int> pse(n, -1), nse(n, n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] > nums[i]) {
                st.pop();
            }
            if (!st.empty()) pse[i] = st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] >= nums[i]) {
                st.pop();
            }
            if (!st.empty()) nse[i] = st.top();
            st.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; i++) {
            long long leftReach = i - pse[i];
            long long rightReach = nse[i] - i;
            total += (long long)nums[i] * leftReach * rightReach;
        }
        return total;
    }

    long long sumSubarrayMaxs(const vector<int>& nums, int n) {
        vector<int> pge(n, -1), nge(n, n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] < nums[i]) {
                st.pop();
            }
            if (!st.empty()) pge[i] = st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] <= nums[i]) {
                st.pop();
            }
            if (!st.empty()) nge[i] = st.top();
            st.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; i++) {
            long long leftReach = i - pge[i];
            long long rightReach = nge[i] - i;
            total += (long long)nums[i] * leftReach * rightReach;
        }
        return total;
    }
};