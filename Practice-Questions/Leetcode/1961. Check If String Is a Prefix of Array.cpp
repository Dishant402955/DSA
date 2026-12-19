class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i=0;
        for(string& str:words){
            for(int j=0;j<str.size();j++){
                if(i>=s.size() || s[i]!=str[j])return false;
                i++;
            }
            if(i==s.size())return true;
        }
        return false;
    }
};
