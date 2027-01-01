/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int> result;
        if(root==nullptr) return result;

        unordered_map<TreeNode*,TreeNode*> parent;
        markParent(root,parent,target);
        unordered_map<TreeNode*,bool> visited;
        queue<TreeNode*> q;
        q.push(target);
        visited[target]=true;

        int curr_level=0;

        while(!q.empty()){
            int size=q.size();

            if(curr_level++ == k)break;
            for(int i=0;i<size;i++){

                TreeNode* current=q.front();q.pop();

                if(current->left && !visited[current->left]){
                    q.push(current->left);
                    visited[current->left]=true;
                }
                if(current->right && !visited[current->right]){
                    q.push(current->right);
                    visited[current->right]=true;
                }
                if(parent[current] && !visited[parent[current]]){
                    q.push(parent[current]);
                    visited[parent[current]]=true;
                }
            }
        }
        while(!q.empty()){
            TreeNode* curr=q.front();q.pop();
            result.push_back(curr->val);
        }
        return result;
    }

    void markParent(TreeNode* root,unordered_map<TreeNode*,TreeNode*>& parent,TreeNode* target){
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
};