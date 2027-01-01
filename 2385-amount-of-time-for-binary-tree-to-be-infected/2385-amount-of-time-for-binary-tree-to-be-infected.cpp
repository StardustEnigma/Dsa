/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int amountOfTime(TreeNode* root, int start) {
        if(root==nullptr) return 0;
        TreeNode* st=dfs(root,start);

        unordered_map<TreeNode*,TreeNode*> parent;
        markParent(root,parent,st);

        unordered_map<TreeNode*,bool> visited;
        queue<TreeNode*>q;
        q.push(st);
        visited[st]=true;
        int level=0;

        while(!q.empty()){
            int size=q.size();
            level++;

            for(int i=0;i<size;i++){
                TreeNode* curr=q.front();
                q.pop();

                if(curr->left && !visited[curr->left]){
                    q.push(curr->left);
                    visited[curr->left]=true;
                }
                if(curr->right && !visited[curr->right]){
                    q.push(curr->right);
                    visited[curr->right]=true;
                }
                if(parent[curr] && !visited[parent[curr]]){
                    q.push(parent[curr]);
                    visited[parent[curr]]=true;
                }
            }
        }
        return level-1;
    }
    void markParent(TreeNode* root,unordered_map<TreeNode*,TreeNode*>& parent,TreeNode* st){
        queue<TreeNode*> q;
        q.push(root);
        while(!q.empty()){
            TreeNode* curr=q.front();
            q.pop();

            if(curr->left){
                parent[curr->left]=curr;
                q.push(curr->left);
            }
            if(curr->right){
                parent[curr->right]=curr;
                q.push(curr->right);
            }
        }
    }
    TreeNode* dfs(TreeNode* root, int start) {
        if (!root) return nullptr;
        if (root->val == start) return root;

        TreeNode* left = dfs(root->left, start);
        if (left) return left;

    return dfs(root->right, start);
}
};