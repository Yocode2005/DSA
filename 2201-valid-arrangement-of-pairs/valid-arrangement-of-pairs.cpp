
class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> indegree, outdegree;
    vector<vector<int>> ans;

    void dfs(int node) {

        while (!adj[node].empty()) {

            int next = adj[node].back();
            adj[node].pop_back();

            dfs(next);
        }

        ans.push_back({node});
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // Step 1: Build the directed graph
        for (auto &p : pairs) {

            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        // Step 2: Find the starting node
        int start = pairs[0][0];

        for (auto &p : pairs) {

            int node = p[0];

            if (outdegree[node] - indegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Step 3: Apply Hierholzer's Algorithm
        dfs(start);

        // Step 4: Reverse the result
        reverse(ans.begin(), ans.end());

        // Step 5: Construct the answer
        vector<vector<int>> result;

        for (int i = 1; i < ans.size(); i++) {
            result.push_back({ans[i - 1][0], ans[i][0]});
        }

        return result;
    }
};
