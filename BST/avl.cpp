#include<iostream>
#include<queue>
#include<vector>
#include<algorithm>
using namespace std;
class Node{
    public:
    int value;
    Node *left;
    Node *right;  
    int height;

    Node(int v):value(v), left(nullptr), right(nullptr), height(1){};

    int getHeight(){
        return height;
    }
};

int maxVal(int a, int b){
    if(a>b){
        return a;
    }
    return b;
}

int getHeight(Node *root){
    if(root==NULL){
        return 0;
    }
    return root->height;
}

void updateHeight(Node *root){
    if(root!=NULL){
        root->height=1+maxVal(getHeight(root->left), getHeight(root->right));
    }
}

int getBalance(Node *root){
    if(root==NULL){
        return 0;
    }
    return getHeight(root->left)-getHeight(root->right);
}

Node *rightRotate(Node *root){
    Node *newRoot=root->left;
    Node *transferredSubtree=newRoot->right;

    newRoot->right=root;
    root->left=transferredSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

Node *leftRotate(Node *root){
    Node *newRoot=root->right;
    Node *transferredSubtree=newRoot->left;

    newRoot->left=root;
    root->right=transferredSubtree;

    updateHeight(root);
    updateHeight(newRoot);
    return newRoot;
}

Node *LR(Node *root){
    //left rotation on left child, right rotation on the root
    root->left=leftRotate(root->left);
    return rightRotate(root);
}

Node *RL(Node *root){
    //right rotation on right child, left rotation on root
    root->right=rightRotate(root->right);
    return leftRotate(root);
}

Node* insert(Node *root, int val){
    if(root==NULL){
        return new Node(val);
    }

    if(val<root->value){
        root->left=insert(root->left, val);
    }
    else if(val>root->value){
        root->right=insert(root->right, val);
    }
    else{
        return root;
    }

    updateHeight(root);

    int balance=getBalance(root);

    //these conditions are checked on the basis of the effect on the tree after insertion:

    //LL
    if(balance>1 && val<root->left->value){
        return rightRotate(root);
    }

    //RR
    if(balance<-1 && val>root->right->value){
        return leftRotate(root);
    }

    //LR
    if(balance>1 && val>root->left->value){
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }

    //RL
    if(balance<-1 && val<root->right->value){
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* minValNode(Node *root){
    Node *curr=root;
    while(curr->left!=NULL){
        curr=curr->left;
    }
    return curr;
}

Node* deleteNode(Node* root,int val){

    if(root==NULL){
        return root;
    }

    if(val<root->value){
        root->left=deleteNode(root->left,val);
    }
    else if(val>root->value){
        root->right=deleteNode(root->right,val);
    }
    else{ //finally at the node which is to be deleted 

        // node has 0 or 1 child
        if(root->left==NULL || root->right==NULL){

            Node* temp;

            if(root->left!=NULL){
                temp=root->left;
            }
            else{
                temp=root->right;
            }

            if(temp==NULL){ //0 children 
                delete root;
                return NULL;
            }
            else{
                Node* old=root;
                root=temp; //child is the new root 
                delete old; //delete the parent / node 
            }
        }

        // node has 2 children
        else{
            Node* temp=minValNode(root->right);

            root->value=temp->value;

            root->right=deleteNode(root->right,temp->value);
        }
    }
    if(root==NULL){
        return root;
    }
    updateHeight(root);
    int balance=getBalance(root);
    // LL
    if(balance>1 && getBalance(root->left)>=0){
        return rightRotate(root);
    }
    // LR
    if(balance>1 && getBalance(root->left)<0){
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }
    // RR
    if(balance<-1 && getBalance(root->right)<=0){
        return leftRotate(root);
    }
    // RL
    if(balance<-1 && getBalance(root->right)>0){
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}
