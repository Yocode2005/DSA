class Solution {
public:
    Node* connect(Node* root) {

        if(root == NULL) return root;

        queue<Node*> q;
        q.push(root);

        while(!q.empty()) {

            int n = q.size();

            for(int i = 0; i < n; i++) {

                Node* curr = q.front();
                q.pop();

                // Connect current node to the next node at the same level
                if(i < n - 1) {
                    curr->next = q.front();
                }

                // Push left and right children
                if(curr->left != NULL) {
                    q.push(curr->left);
                }

                if(curr->right != NULL) {
                    q.push(curr->right);
                }
            }
        }

        return root;
    }
};