
class Solution {
public:
    int findMinDifference(vector<string>& timePoints) {

        vector<int> minutes;

        // Convert time into minutes
        for(string time : timePoints) {

            int hours = stoi(time.substr(0, 2));
            int mins = stoi(time.substr(3, 2));

            int total = hours * 60 + mins;

            minutes.push_back(total);
        }

        // Sort all times
        sort(minutes.begin(), minutes.end());

        int ans = INT_MAX;

        // Find difference between adjacent times
        for(int i = 1; i < minutes.size(); i++) {

            ans = min(ans, minutes[i] - minutes[i-1]);
        }

        // Check circular difference (midnight)
        int circular = 1440 - minutes.back() + minutes[0];

        ans = min(ans, circular);

        return ans;
    }
};
