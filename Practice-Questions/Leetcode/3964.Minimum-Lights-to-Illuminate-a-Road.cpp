class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int>glow(n,0);

        int len = -1;
        for(int i=0;i<n;i++){
            if(lights[i]>0)len = max(len,i+lights[i]);
            if(i<=len)glow[i] = 1;
        }

        len = n;
        for(int i=n-1;i>=0;i--){
            if(lights[i]>0)len = min(len,i-lights[i]);
            if(i>=len)glow[i] = 1;
        }

        int cnt = 0;
        int i = 0;
        while(i<n){
            if(glow[i]==1){
                i++;
            }
            else{
                cnt++;
                i+=3;
            }
        }
        return cnt;
    }
};
