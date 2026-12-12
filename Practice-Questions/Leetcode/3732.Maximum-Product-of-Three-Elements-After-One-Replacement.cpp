class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int mx1 = (abs(nums[0]) > abs(nums[1])) ? 0 : 1;
        int mx2 = (abs(nums[0]) > abs(nums[1])) ? 1 : 0;

        for (int i = 2; i < nums.size(); i++) {

            int x = abs(nums[i]);

            if (x > abs(nums[mx1])) {
                mx2 = mx1;
                mx1 = i;
            }

            else if (x > abs(nums[mx2])) {
                mx2 = i;
            }
        }

        return abs(1LL * nums[mx1] * nums[mx2]) * 1e5;
    }
};
