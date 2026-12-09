class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        vector<int> arr = nums;
        sort(arr.begin(), arr.end());

        vector<pair<int, int>> freq;

        for (int i = 0; i < arr.size();) {
            int count = 0;
            int num = arr[i];

            while (i < arr.size() && arr[i] == num) {
                count++;
                i++;
            }

            freq.push_back({count, num});
        }

        sort(freq.begin(), freq.end(), greater<pair<int, int>>());

        vector<int> ans;

        for (int i = 0; i < k; i++) {
            ans.push_back(freq[i].second);
        }

        return ans;
    }
};