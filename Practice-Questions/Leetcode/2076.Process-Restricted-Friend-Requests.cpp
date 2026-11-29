class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.assign(n, 0);
        sz.assign(n, 1);
        for (int i = 0; i < n; i++) parent[i] = i;

        vector<bool> result(requests.size(), false);
        for (int i = 0; i < (int)requests.size(); i++) {
            int ru = find(requests[i][0]);
            int rv = find(requests[i][1]);

            if (ru == rv) {
                result[i] = true;
                continue;
            }

            bool ok = true;
            for (auto& r : restrictions) {
                int rx = find(r[0]);
                int ry = find(r[1]);
                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                if (sz[ru] < sz[rv]) swap(ru, rv);
                parent[rv] = ru;
                sz[ru] += sz[rv];
                result[i] = true;
            }
        }
        return result;
    }
};
