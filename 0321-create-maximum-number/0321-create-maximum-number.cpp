
class Solution {
public:

    // Get maximum subsequence of length k
    vector<int> maxSubsequence(vector<int>& nums, int k) {
        vector<int> st;

        int drop = nums.size() - k;

        for (int x : nums) {

            while (!st.empty() && drop > 0 && st.back() < x) {
                st.pop_back();
                drop--;
            }

            st.push_back(x);
        }

        st.resize(k);

        return st;
    }

    // Compare remaining suffixes
    bool greater(vector<int>& a, int i,
                 vector<int>& b, int j) {

        while (i < a.size() && j < b.size() &&
               a[i] == b[j]) {
            i++;
            j++;
        }

        if (j == b.size()) return true;

        if (i == a.size()) return false;

        return a[i] > b[j];
    }

    // Merge two subsequences
    vector<int> merge(vector<int>& a, vector<int>& b) {

        vector<int> result;

        int i = 0, j = 0;

        while (i < a.size() || j < b.size()) {

            if (greater(a, i, b, j)) {
                result.push_back(a[i]);
                i++;
            }
            else {
                result.push_back(b[j]);
                j++;
            }
        }

        return result;
    }

    vector<int> maxNumber(vector<int>& nums1,
                          vector<int>& nums2,
                          int k) {

        int m = nums1.size();
        int n = nums2.size();

        vector<int> best;

        int start = max(0, k - n);
        int end = min(k, m);

        for (int i = start; i <= end; i++) {

            int j = k - i;

            vector<int> a = maxSubsequence(nums1, i);
            vector<int> b = maxSubsequence(nums2, j);

            vector<int> candidate = merge(a, b);

            if (best.empty() ||
                greater(candidate, 0, best, 0)) {

                best = candidate;
            }
        }

        return best;
    }
};
