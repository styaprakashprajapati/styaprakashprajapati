
class Solution {
public:

    unordered_set<string> st;

    bool solve(string& word, int start,
               vector<int>& dp) {

        int n = word.size();

        // Entire word is divided successfully
        if (start == n) {
            return true;
        }

        // Already calculated
        if (dp[start] != -1) {
            return dp[start];
        }

        string temp = "";

        for (int i = start; i < n; i++) {

            temp += word[i];

            // Check if this part is a valid word
            if (st.count(temp)) {

                // Try to divide the remaining part
                if (solve(word, i + 1, dp)) {
                    return dp[start] = true;
                }
            }
        }

        return dp[start] = false;
    }

    vector<string> findAllConcatenatedWordsInADict(
        vector<string>& words) {

        vector<string> ans;

        // Store all words
        for (string& word : words) {
            st.insert(word);
        }

        for (string& word : words) {

            // Remove current word to avoid using itself
            st.erase(word);

            vector<int> dp(word.size(), -1);

            if (solve(word, 0, dp)) {
                ans.push_back(word);
            }

            // Restore current word
            st.insert(word);
        }

        return ans;
    }
};
