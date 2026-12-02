class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n), rank(n, 0);

        iota(parent.begin(), parent.end(), 0);

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        for (auto& p : pairs) {
            int u = find(p[0]);
            int v = find(p[1]);

            if (u != v) {
                if (rank[u] < rank[v])
                    swap(u, v);

                parent[v] = u;

                if (rank[u] == rank[v])
                    rank[u]++;
            }
        }

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(i);

        for (auto& [root, indices] : groups) {
            string chars;

            for (int i : indices)
                chars += s[i];

            sort(chars.begin(), chars.end());

            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++)
                s[indices[i]] = chars[i];
        }

        return s;
    }
};