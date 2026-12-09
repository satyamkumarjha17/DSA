class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool mp[128][128] = {};

        for (auto &m : mappings) {
            mp[(unsigned char)m[0]][(unsigned char)m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool valid = true;

            for (int j = 0; j < m; j++) {
                if (sub[j] != s[i + j] &&
                    !mp[(unsigned char)sub[j]][(unsigned char)s[i + j]]) {
                    valid = false;
                    break;
                }
            }

            if (valid) return true;
        }

        return false;
    }
};