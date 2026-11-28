
class Solution {
public:
    unordered_map<string, vector<pair<string, double>>> adj;

    double dfs(string src, string dest,
               unordered_set<string>& visited) {

        if (src == dest) return 1.0;

        visited.insert(src);

        for (auto& edge : adj[src]) {
            string next = edge.first;
            double weight = edge.second;

            if (visited.count(next)) continue;

            double result = dfs(next, dest, visited);

            if (result != -1.0) {
                return weight * result;
            }
        }

        return -1.0;
    }

    vector<double> calcEquation(
        vector<vector<string>>& equations,
        vector<double>& values,
        vector<vector<string>>& queries
    ) {
        // Step 1: Build graph
        for (int i = 0; i < equations.size(); i++) {
            string a = equations[i][0];
            string b = equations[i][1];
            double val = values[i];

            adj[a].push_back({b, val});
            adj[b].push_back({a, 1.0 / val});
        }

        // Step 2: Answer queries
        vector<double> ans;

        for (auto& q : queries) {
            string src = q[0];
            string dest = q[1];

            if (!adj.count(src) || !adj.count(dest)) {
                ans.push_back(-1.0);
                continue;
            }

            unordered_set<string> visited;

            ans.push_back(dfs(src, dest, visited));
        }

        return ans;
    }
};
