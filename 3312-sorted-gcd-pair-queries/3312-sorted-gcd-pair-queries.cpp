
class Solution {
public:
    vector<int> gcdValues(vector<int>& nums, vector<long long>& queries) {
        int mx = *max_element(nums.begin(), nums.end());

        vector<long long> freq(mx + 1, 0);

        for(int x : nums) {
            freq[x]++;
        }

        // Count pairs divisible by each number
        vector<long long> cnt(mx + 1, 0);

        for(int i = mx; i >= 1; i--) {
            long long total = 0;

            for(int j = i; j <= mx; j += i) {
                total += freq[j];
            }

            cnt[i] = total * (total - 1) / 2;

            // Remove pairs counted by larger GCDs
            for(int j = i * 2; j <= mx; j += i) {
                cnt[i] -= cnt[j];
            }
        }

        // Prefix sum
        vector<long long> prefix(mx + 1, 0);

        for(int i = 1; i <= mx; i++) {
            prefix[i] = prefix[i - 1] + cnt[i];
        }

        // Answer queries
        vector<int> ans;

        for(long long q : queries) {
            int low = 1, high = mx;

            while(low < high) {
                int mid = low + (high - low) / 2;

                if(prefix[mid] > q) {
                    high = mid;
                }
                else {
                    low = mid + 1;
                }
            }

            ans.push_back(low);
        }

        return ans;
    }
};
