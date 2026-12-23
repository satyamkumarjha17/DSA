class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        vector<int> last(26, -1);

        for (int i = 0; i < s.size(); i++) {
            last[s[i] - 'a'] = i;

            for (int j = 0; j < 26; j++) {
                ans += last[j] + 1;
            }
        }

        return ans;
    }
};