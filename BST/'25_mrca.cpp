#include<iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

int maxVal(int a, int b) {
    if(a>b) {
        return a;
    }
    return b;
}

int getHeight(Node* root) {
    if(root==NULL) {
        return 0;
    }
    return root->height;
}

void updateHeight(Node* root) {
    if(root!=NULL) {
        updateHeight(root->left);
        updateHeight(root->right);

        root->height=1+maxVal(getHeight(root->left), getHeight(root->right));
    }
}

// find LCA of deepest leaves
Node* findMRCA(Node* root, int depth) {
    if(root==NULL) {
        return NULL;
    }

    if(depth==1) {
        return root;
    }

    Node* left = findMRCA(root->left, depth-1);
    Node* right = findMRCA(root->right, depth-1);

    if(left!=NULL && right!=NULL) {
        return root;
    }

    if(left!=NULL) {
        return left;
    }

    return right;
}

// wrapper function
Node* lcaDeepestLeaves(Node* root) {
    if(root==NULL) {
        return NULL;
    }

    updateHeight(root);

    int depth = getHeight(root);

    return findMRCA(root, depth);
}

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);

    Node* ans = lcaDeepestLeaves(root);

    if(ans!=NULL) {
        cout<<"LCA of deepest leaves: "<<ans->data<<endl;
    }

    cout<<"Tree height: "<<getHeight(root)<<endl;

    return 0;
}
