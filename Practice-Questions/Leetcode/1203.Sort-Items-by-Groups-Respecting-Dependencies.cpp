class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& graph, vector<int>& indegree) {
        queue<int> q;
        
        for (int i = 0; i < graph.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> result;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            result.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;
                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (result.size() != graph.size())
            return {};

        return result;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        
        // Give unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // Item graph
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        // Group graph
        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                
                // Item dependency: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // If they belong to different groups
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Remove duplicate group edges
        for (int i = 0; i < m; i++) {
            sort(groupGraph[i].begin(), groupGraph[i].end());
            groupGraph[i].erase(
                unique(groupGraph[i].begin(), groupGraph[i].end()),
                groupGraph[i].end()
            );
        }

        // Recalculate group indegree after removing duplicates
        fill(groupIndegree.begin(), groupIndegree.end(), 0);

        for (int u = 0; u < m; u++) {
            for (int v : groupGraph[u]) {
                groupIndegree[v]++;
            }
        }

        // Sort groups
        vector<int> groupOrder =
            topologicalSort(groupGraph, groupIndegree);

        if (groupOrder.empty())
            return {};

        // Sort items
        vector<int> itemOrder =
            topologicalSort(itemGraph, itemIndegree);

        if (itemOrder.empty())
            return {};

        // Put items into their respective groups
        vector<vector<int>> itemsInGroup(m);

        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Build final answer according to group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
