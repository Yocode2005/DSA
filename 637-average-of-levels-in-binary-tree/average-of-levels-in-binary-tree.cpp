class Solution {
public:
    vector<double> averageOfLevels(TreeNode* root) {
        if(!root) return {};

        queue<TreeNode*> pq;
        pq.push(root);

        vector<double> ans;

        while(!pq.empty()) {
            int n = pq.size();
            double sum = 0;

            for(int i = 0; i < n; i++) {
                TreeNode* node = pq.front();
                pq.pop();

                sum += node->val;

                if(node->left) pq.push(node->left);
                if(node->right) pq.push(node->right);
            }

            ans.push_back(sum / n);
        }

        return ans;
    }
};