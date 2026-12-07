
class Solution {
public:

    vector<vector<int>> ans;
    vector<int> temp;

    void solve(int start, int k, int n) {

        // Valid combination
        if(k == 0 && n == 0) {
            ans.push_back(temp);
            return;
        }

        // Invalid condition
        if(k == 0 || n < 0) {
            return;
        }

        for(int i = start; i <= 9; i++) {

            // Choose
            temp.push_back(i);

            // Explore
            solve(i + 1, k - 1, n - i);

            // Backtrack
            temp.pop_back();
        }
    }

    vector<vector<int>> combinationSum3(int k, int n) {

        solve(1, k, n);

        return ans;
    }
};
