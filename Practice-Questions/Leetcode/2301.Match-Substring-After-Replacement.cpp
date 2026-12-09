#include <vector>
#include <string>

using namespace std;

class Solution {
private:
    // Flat 128x128 table for O(1) lookup of allowed character replacements
    bool canReplace[128][128] = {};

    // Helper 1: Builds the lookup table from the mappings list
    void buildReplacementTable(const vector<vector<char>>& mappings) {
        // Every character can implicitly match itself
        for (int i = 0; i < 128; ++i) {
            canReplace[i][i] = true;
        }
        
        // Record valid replacements: oldChar -> newChar
        for (const auto& pair : mappings) {
            unsigned char oldChar = pair[0];
            unsigned char newChar = pair[1];
            canReplace[oldChar][newChar] = true;
        }
    }

    // Helper 2: Checks if 'sub' matches the substring of 's' starting at 'startIdx'
    bool isMatchAt(const string& s, const string& sub, int startIdx) const {
        int m = sub.length();
        for (int j = 0; j < m; ++j) {
            unsigned char subChar = sub[j];
            unsigned char sChar = s[startIdx + j];
            
            // Early exit on the very first character mismatch
            if (!canReplace[subChar][sChar]) {
                return false;
            }
        }
        return true;
    }

public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.length();
        int m = sub.length();
        
        if (m > n) return false;

        buildReplacementTable(mappings);

        // Slide 'sub' across every valid starting position in 's'
        for (int i = 0; i <= n - m; ++i) {
            if (isMatchAt(s, sub, i)) {
                return true;
            }
        }

        return false;
    }
};
