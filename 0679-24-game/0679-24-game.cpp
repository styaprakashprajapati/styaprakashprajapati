class Solution {
public:

    bool solve(vector<double>& nums) {

        // Base case
        if(nums.size() == 1) {
            return abs(nums[0] - 24.0) < 1e-6;
        }

        int n = nums.size();

        // Pick any two numbers
        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {

                vector<double> next;

                // Remaining numbers
                for(int k = 0; k < n; k++) {
                    if(k != i && k != j) {
                        next.push_back(nums[k]);
                    }
                }

                double a = nums[i];
                double b = nums[j];

                vector<double> results = {
                    a + b,
                    a - b,
                    b - a,
                    a * b
                };

                if(abs(b) > 1e-6) {
                    results.push_back(a / b);
                }

                if(abs(a) > 1e-6) {
                    results.push_back(b / a);
                }

                // Try every operation
                for(double val : results) {

                    next.push_back(val);

                    if(solve(next)) {
                        return true;
                    }

                    // Backtrack
                    next.pop_back();
                }
            }
        }

        return false;
    }

    bool judgePoint24(vector<int>& cards) {

        vector<double> nums;

        for(int x : cards) {
            nums.push_back(x);
        }

        return solve(nums);
    }
};
