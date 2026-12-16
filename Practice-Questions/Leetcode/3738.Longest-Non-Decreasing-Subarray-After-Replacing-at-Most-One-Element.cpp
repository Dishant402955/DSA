class Solution {
public:
    int longestSubarray(vector<int>& a) {
        int n = a.size(), ans = 1, prev = 0, s = 0;
        for (int i = 1; i <= n; i++) {
            if (i == n || a[i] < a[i - 1]) {
                int len = i - s;
                ans = max(ans, len);
                if (prev > 0) {
                    int e = s - 1;
                    ans = max({ans, prev + 1, len + 1});
                    if (prev == 1 || len == 1 || a[e - 1] <= a[s] || a[e] <= a[s + 1])
                        ans = max(ans, prev + len);
                }
                prev = len;
                s = i;
            }
        }
        return ans;
    }
};
