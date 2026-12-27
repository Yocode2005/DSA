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

                // Connect nodes at the same level
                if(i < n - 1) {
                    curr->next = q.front();
                }
                else {
                    curr->next = NULL;
                }

                // Push left child
                if(curr->left != NULL) {
                    q.push(curr->left);
                }

                // Push right child
                if(curr->right != NULL) {
                    q.push(curr->right);
                }
            }
        }

        return root;
    }
};