class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {

        queue<int> q;

        for(int i = 0; i < adj.size(); i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while(!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int next : adj[node]) {

                indegree[next]--;

                if(indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if(ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graph for items and groups
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                // Add group dependency only if groups differ
                if(group[prev] != group[i]) {

                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort groups
        vector<int> groupOrder = topoSort(groupAdj, groupIndegree);

        if(groupOrder.empty()) {
            return {};
        }

        // Topological sort items
        vector<int> itemOrder = topoSort(itemAdj, itemIndegree);

        if(itemOrder.empty()) {
            return {};
        }

        // Store sorted items group-wise
        vector<vector<int>> groupedItems(m);

        for(int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer using group ordering
        vector<int> ans;

        for(int g : groupOrder) {

            for(int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};