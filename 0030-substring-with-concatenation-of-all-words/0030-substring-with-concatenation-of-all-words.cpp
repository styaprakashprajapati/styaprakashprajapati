
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {

        vector<int> ans;

        int n = s.size();
        int m = words.size();
        int len = words[0].size();

        int totalLen = m * len;

        if(n < totalLen) {
            return ans;
        }

        unordered_map<string, int> mp;

        // Store required word frequency
        for(string word : words) {
            mp[word]++;
        }

        // Try every possible offset
        for(int i = 0; i < len; i++) {

            unordered_map<string, int> seen;

            int left = i;
            int count = 0;

            for(int right = i; right + len <= n; right += len) {

                string word = s.substr(right, len);

                // Invalid word
                if(mp.find(word) == mp.end()) {

                    seen.clear();
                    count = 0;
                    left = right + len;

                    continue;
                }

                seen[word]++;
                count++;

                // Too many occurrences
                while(seen[word] > mp[word]) {

                    string leftWord = s.substr(left, len);

                    seen[leftWord]--;
                    count--;

                    left += len;
                }

                // Found all words
                if(count == m) {

                    ans.push_back(left);

                    string leftWord = s.substr(left, len);

                    seen[leftWord]--;
                    count--;

                    left += len;
                }
            }
        }

        sort(ans.begin(), ans.end());

        return ans;
    }
};
