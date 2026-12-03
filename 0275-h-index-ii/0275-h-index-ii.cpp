
class Solution {
public:
    int hIndex(vector<int>& citations) {

        int n = citations.size();

        int left = 0;
        int right = n - 1;

        while (left <= right) {

            int mid = left + (right - left) / 2;

            int papers = n - mid;

            if (citations[mid] >= papers) {

                // Try to find a bigger H-index
                right = mid - 1;

            } else {

                // Need more citations
                left = mid + 1;
            }
        }

        return n - left;
    }
};
