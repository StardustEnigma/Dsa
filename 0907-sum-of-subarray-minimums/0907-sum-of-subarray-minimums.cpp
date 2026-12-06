class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int n=arr.size();
        const int MOD = 1e9+7;

        vector<int> left(n,-1);
        vector<int> right(n,n);
        stack<int> st;

        for(int i=0;i<n;i++){
            while(!st.empty() && arr[st.top()] > arr[i]){
                st.pop();
            }
            if(!st.empty()){
                left[i]=st.top();
            }
            st.push(i);
        }
        while(!st.empty()) st.pop();

        for(int i=n-1;i>=0;i--){

            while(!st.empty() && arr[st.top()] >= arr[i]){
                st.pop();
            }
            if(!st.empty()){
                right[i]=st.top();
            }
            st.push(i);
        }
        long long totalSum=0;
        for(int i=0;i<n;i++){
            long long leftReach=i-left[i];
            long long rightReach=right[i]-i;

            totalSum=(totalSum +(arr[i]*leftReach % MOD) * rightReach % MOD) % MOD;
        }
        return totalSum;
    }
};