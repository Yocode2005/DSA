/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
public:
    Node* connect(Node* root) {
        if(root == NULL || root->left == NULL){
            return root;
        }
        queue<Node*>pq;
        pq.push(root);
        pq.push(NULL);
        Node* prev = NULL;
        while(!pq.empty()){
            Node* curr = pq.front();
            pq.pop();
            if(curr == NULL){
                if(pq.size() == 0){
                    break;
                }
                pq.push(NULL);
            }else{
                if(curr->left != NULL) pq.push(curr->left);
                if(curr->right != NULL) pq.push(curr->right);
                if(prev != NULL){
                    prev->next = curr;
                }
            }
            prev = curr;
        }
        return root;
    }
};