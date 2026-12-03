class Solution {
public:
    vector<int> topSort(vector<vector<int>>& graph, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int i = 0; i < graph[u].size(); i++) {
                int v = graph[u][i];
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (ans.size() != graph.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < beforeItems[i].size(); j++) {
                int prev = beforeItems[i][j];

                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topSort(itemGraph, itemIndegree);
        vector<int> groupOrder = topSort(groupGraph, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }

        vector<vector<int>> orderedGroups(m);

        for (int i = 0; i < itemOrder.size(); i++) {
            int item = itemOrder[i];
            orderedGroups[group[item]].push_back(item);
        }

        vector<int> result;

        for (int i = 0; i < groupOrder.size(); i++) {
            int g = groupOrder[i];

            for (int j = 0; j < orderedGroups[g].size(); j++) {
                result.push_back(orderedGroups[g][j]);
            }
        }

        return result;
    }
};