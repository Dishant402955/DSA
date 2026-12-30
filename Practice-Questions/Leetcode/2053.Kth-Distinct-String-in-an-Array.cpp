class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        unordered_map<string, int> m;
        string ans = "";

        // Step 1: Count frequency of every string
        for(auto it : arr){
            m[it]++;
        }

        // Step 2: Find the kth distinct string
        for(int i = 0; i < arr.size(); i++){

            if(m[arr[i]] == 1){
                k--;
            }

            if(k == 0){
                ans = arr[i];
                break;
            }
        }

        return ans;
    }
};
