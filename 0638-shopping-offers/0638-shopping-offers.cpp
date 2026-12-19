
class Solution {
public:
    map<vector<int>, int> dp;

    int solve(vector<int>& price,
              vector<vector<int>>& special,
              vector<int>& needs) {

        // Already calculated?
        if (dp.count(needs)) {
            return dp[needs];
        }

        // Buy everything individually
        int ans = 0;

        for (int i = 0; i < needs.size(); i++) {
            ans += needs[i] * price[i];
        }

        // Try every special offer
        for (auto& offer : special) {

            vector<int> newNeeds = needs;
            bool valid = true;

            // Check whether offer can be used
            for (int i = 0; i < needs.size(); i++) {

                newNeeds[i] -= offer[i];

                if (newNeeds[i] < 0) {
                    valid = false;
                    break;
                }
            }

            // Offer is not valid
            if (!valid) continue;

            // Avoid offers that do not reduce any need
            if (newNeeds == needs) continue;

            // Apply offer and calculate remaining cost
            int cost = offer.back() +
                       solve(price, special, newNeeds);

            ans = min(ans, cost);
        }

        return dp[needs] = ans;
    }

    int shoppingOffers(vector<int>& price,
                       vector<vector<int>>& special,
                       vector<int>& needs) {

        return solve(price, special, needs);
    }
};
