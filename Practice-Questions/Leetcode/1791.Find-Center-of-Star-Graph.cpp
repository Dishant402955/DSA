class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size();
        unordered_map<int, int> mpp;

        for(int i = 0; i<n; i++){
            int u = edges[i][0];
            int v = edges[i][1];

            mpp[u]++;
            mpp[v]++;
        }

        int ans = 0;
        int maxi = 0;
        for(auto it: mpp){
            if(it.second > maxi){
                maxi = it.second;
                ans = it.first;
            }
        }
        
        return ans;
    }
};
