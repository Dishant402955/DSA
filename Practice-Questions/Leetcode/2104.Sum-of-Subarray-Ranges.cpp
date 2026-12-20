
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {

        int n = nums.size();

        vector<int> pg(n), ng(n);
        vector<int> ps(n), ns(n);

        stack<int> st;
        for (int i = 0; i < n; i++) {

            while (!st.empty() &&
                   nums[st.top()] <= nums[i]) {
                st.pop();
            }

            pg[i] = st.empty() ? -1 : st.top();

            st.push(i);
        }

        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; i--) {

            while (!st.empty() &&
                   nums[st.top()] < nums[i]) {
                st.pop();
            }

            ng[i] = st.empty() ? n : st.top();

            st.push(i);
        }

        while (!st.empty()) st.pop();
        for (int i = 0; i < n; i++) {

            while (!st.empty() &&
                   nums[st.top()] >= nums[i]) {
                st.pop();
            }

            ps[i] = st.empty() ? -1 : st.top();

            st.push(i);
        }

        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; i--) {

            while (!st.empty() &&
                   nums[st.top()] > nums[i]) {
                st.pop();
            }

            ns[i] = st.empty() ? n : st.top();

            st.push(i);
        }

        long long maxSum = 0;
        long long minSum = 0;

        for (int i = 0; i < n; i++) {

            long long leftMax = i - pg[i];
            long long rightMax = ng[i] - i;

            long long leftMin = i - ps[i];
            long long rightMin = ns[i] - i;

            maxSum += 1LL * nums[i] *
                      leftMax * rightMax;

            minSum += 1LL * nums[i] *
                      leftMin * rightMin;
        }

        return maxSum - minSum;
    }
};
