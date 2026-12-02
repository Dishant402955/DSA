class DSU {
public:
    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return;
        }

        if (size[a] < size[b]) {
            swap(a, b);
        }

        parent[b] = a;
        size[a] += size[b];
    }

private:
    vector<int> parent;
    vector<int> size;
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = (int)s.size();
        DSU dsu(n);

        for (const vector<int>& pair : pairs) {
            dsu.unite(pair[0], pair[1]);
        }

        vector<vector<int>> groups(n);
        for (int i = 0; i < n; i++) {
            groups[dsu.find(i)].push_back(i);
        }

        for (const vector<int>& indices : groups) {
            if (indices.size() <= 1) {
                continue;
            }

            int count[26] = {};
            for (int index : indices) {
                count[s[index] - 'a']++;
            }

            int pos = 0;
            for (int c = 0; c < 26; c++) {
                while (count[c]-- > 0) {
                    s[indices[pos++]] = (char)('a' + c);
                }
            }
        }

        return s;
    }
};
