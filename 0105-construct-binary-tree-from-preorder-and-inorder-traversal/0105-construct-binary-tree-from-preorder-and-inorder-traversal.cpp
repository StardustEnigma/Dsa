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
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if(preorder.size()!=inorder.size()) return nullptr;

        map<int,int> mp;

        for(int i=0;i<inorder.size();i++){
            mp[inorder[i]]=i;
        }

        return buildPreTree(inorder,0,inorder.size()-1,preorder,0,preorder.size()-1,mp);
    }

    TreeNode* buildPreTree(vector<int>& inorder,int is,int ie,vector<int>& preorder,int ps,int pe,map<int,int>& mp){
        if(is>ie || ps>pe) return nullptr;
        
        TreeNode* root=new TreeNode(preorder[ps]);
        int inRoot=mp[preorder[ps]];
        int numsLeft=inRoot-is;

        root->left=buildPreTree(inorder,is,inRoot-1,preorder,ps+1,ps+numsLeft,mp);
        root->right=buildPreTree(inorder,inRoot+1,ie,preorder,ps+numsLeft+1,pe,mp);
        return root;
    }
};