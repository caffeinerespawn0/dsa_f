#include<iostream>
#include<vector>
#include<queue> 
#include<algorithm>
using namespace std;
class Node{
    public:
    int data; 
    Node *left; 
    Node *right; 
    Node(int val){
        data=val;
        left=NULL; 
        right=NULL; 
    }
}; 
class BST{
    public:
    Node *root; 
    BST(){
        root=NULL; 
    }
    //inserting a root 
    void createRoot(int val){
        root=new Node(val);  
    }
    Node *insertBST(Node* root, int val){
        if(root==NULL){
            return new Node(val); 
        }
        if(val<root->data){
            root->left=insertBST(root->left,val); 
        }
        else{
            root->right=insertBST(root->right,val); 
        }
        return root; 
    }
    void inOrder(Node *root){   //left,root,right
        if(root==NULL){
            return; 
        }
        inOrder(root->left); 
        cout<<root->data<<" "; 
        inOrder(root->right); 
    }
    void preOrder(Node *root){ //node, left, right
        if(root==NULL){
            return; 
        }
        cout<<root->data<<" "; 
        preOrder(root->left); 
        preOrder(root->right); 
    }
    void postOrder(Node *root){  //left, right, node 
        if(root==NULL){
            return; 
        }
        postOrder(root->left); 
        postOrder(root->right); 
        cout<<root->data<<" "; 
    }
    //searching in bst 
    bool searchBST(Node *root, int val){
        if(root==NULL){
            return false; 
        }
        if(root->data==val){
            return true; 
        }
        else if(root->data>val){
            return searchBST(root->left,val); 
        }
        else{
            return searchBST(root->right, val); 
        }
    }
    //find min considering that the leftmost node is the minimum node in BST
    Node *findMin(Node *root){
        while(root && root->left!=NULL){
        root=root->left;
        }
        return root; 
    }
    Node *deleteBST(Node *root, int val){
        if(root==NULL){
            return root; 
        }
        if(val<root->data){
            root->left=deleteBST(root->left, val); 
        }
        else if(val>root->data){
            root->right=deleteBST(root->right,val); 
        }
        else{
            //val is now found at root i.e. root->data==val
            //case1: no child 
            if(root->left==NULL && root->right==NULL){
                delete root; 
                root=NULL; 
            }
            //case2: one child
            else if(root->left==NULL){
                Node *temp=root->right; 
                delete root; 
                return temp; //this will return to the function call where root->right=deleteBST(root->right, val); was called swapping the root with its right child
            }
            else if(root->right==NULL){
                Node *temp=root->left; 
                delete root; 
                return temp; 
            }
            //case3: two children 
            else{
                Node *temp=findMin(root->right); 
                root->data=temp->data;
                root->right=deleteBST(root->right, temp->data);
            } 
        }
        return root;
        
    }
    bool isCompleteBinaryTree(Node* root){
        if (root==NULL){
            return true; 
        }
       queue<Node *>q; 
       q.push(root);
       bool nullFound=false;  
       while(!q.empty()){
           Node *curr=q.front(); 
           q.pop(); 
           if(curr==NULL){
            nullFound=true; 
           }
           else{
            if(nullFound==true){
                return false; 
            }
            q.push(curr->left); 
            q.push(curr->right); 
           }
    }
    return true; 
    }
    bool isFullBinaryTree(Node* root){
        if(root==NULL){
            return true; 
        }
        else if(root->left==NULL && root->right==NULL){
            return true; 
        }
        else if(root->left!=NULL && root->right!=NULL){
            return isFullBinaryTree(root->left) && isFullBinaryTree(root->right); 
        }
        return false; 
    }
    //finding max height by traversing through each level of the tree and finding the max height of left and right subtrees
    int maxHeight(Node* root){
        if(root==NULL){
            return 0; 
        }
        int lh=maxHeight(root->left); 
        int rn=maxHeight(root->right); 
        return max(lh,rn)+1;
    }
    int countNodes(Node* root){
        if(root==NULL){
            return 0; 
        }
        return 1+countNodes(root->left)+countNodes(root->right); 
    }
    void levelOrder(Node* root){
        if(root==NULL){
            return; 
        }
        queue<Node *>q; 
        q.push(root); 
        while(!q.empty()){
            Node *curr=q.front(); 
            q.pop(); 
            cout<<curr->data; 
            if(curr->left){
                q.push(curr->left); 
            }
            if(curr->right){
                q.push(curr->right); 
            }
            cout<<" "; 
        }
    }
}; 
int main(){
    BST tree; 
    tree.createRoot(10); 
    tree.insertBST(tree.root,5); //important to insert root as a properly created node and not just a value, hence we use tree.root as the root node to insert the value 5
    tree.insertBST(tree.root,15);
    tree.insertBST(tree.root,8); 
    tree.insertBST(tree.root,3);
    tree.insertBST(tree.root,12);
    tree.levelOrder(tree.root); 
    tree.deleteBST(tree.root,5);
    tree.levelOrder(tree.root);
}