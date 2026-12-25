class Solution {
public:
    vector<int> largestValues(TreeNode* root) {
        vector<int> ans;
        if (!root) return ans;

        queue<TreeNode*> pq;
        pq.push(root);

        while (!pq.empty()) {
            int n = pq.size();
            int maxi = INT_MIN;

            for (int i = 0; i < n; i++) {
                TreeNode* node = pq.front();
                pq.pop();

                maxi = max(maxi, node->val);

                if (node->left) pq.push(node->left);
                if (node->right) pq.push(node->right);
            }

            ans.push_back(maxi);
        }

        return ans;
    }
};