
class Solution {
public:
    int findRadius(vector<int>& houses, vector<int>& heaters) {

        sort(heaters.begin(), heaters.end());

        long long ans = 0;

        for (int house : houses) {

            auto it = lower_bound(
                heaters.begin(),
                heaters.end(),
                house
            );

            long long right = LLONG_MAX;
            long long left = LLONG_MAX;

            // Heater on the right
            if (it != heaters.end()) {
                right = (long long)*it - house;
            }

            // Heater on the left
            if (it != heaters.begin()) {
                left = (long long)house - *prev(it);
            }

            // Nearest heater
            long long distance = min(left, right);

            // Maximum required distance
            ans = max(ans, distance);
        }

        return (int)ans;
    }
};
