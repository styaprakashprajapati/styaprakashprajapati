
class Solution {
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = intervals.size();

        vector<pair<int,int>> starts;
        vector<int> ans(n, -1);

        // Store start and original index
        for(int i = 0; i < n; i++) {
            starts.push_back({intervals[i][0], i});
        }

        // Sort according to start
        sort(starts.begin(), starts.end());

        // Binary Search
        for(int i = 0; i < n; i++) {
            int target = intervals[i][1];

            int low = 0, high = n - 1;
            int result = -1;

            while(low <= high) {
                int mid = low + (high - low) / 2;

                if(starts[mid].first >= target) {
                    result = starts[mid].second;
                    high = mid - 1;
                }
                else {
                    low = mid + 1;
                }
            }

            ans[i] = result;
        }

        return ans;
    }
};
