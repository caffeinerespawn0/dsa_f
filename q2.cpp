
#include<iostream>
#include<queue>
using namespace std;

class Node{
public:
    int value;
    Node *left;
    Node *right;
    int height;

    Node(int v){
        value=v;
        left=NULL;
        right=NULL;
        height=1;
    }
};

// ---------------- BST FUNCTIONS ----------------

Node* insertBST(Node *root,int val){
    if(root==NULL){
        return new Node(val);
    }

    if(val<root->value){
        root->left=insertBST(root->left,val);
    }
    else if(val>root->value){
        root->right=insertBST(root->right,val);
    }

    return root;
}

// ---------------- AVL HELPER FUNCTIONS ----------------

int maxVal(int a,int b){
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
        root->height=1+maxVal(getHeight(root->left),getHeight(root->right));
    }
}

int getBalance(Node *root){
    if(root==NULL){
        return 0;
    }
    return getHeight(root->left)-getHeight(root->right);
}

// ---------------- AVL ROTATIONS ----------------

Node* rightRotate(Node *root){
    Node *newRoot=root->left;
    Node *transferredSubtree=newRoot->right;

    newRoot->right=root;
    root->left=transferredSubtree;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

Node* leftRotate(Node *root){
    Node *newRoot=root->right;
    Node *transferredSubtree=newRoot->left;

    newRoot->left=root;
    root->right=transferredSubtree;

    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// ---------------- AVL INSERTION ----------------

Node* insertAVL(Node *root,int val){
    if(root==NULL){
        return new Node(val);
    }

    if(val<root->value){
        root->left=insertAVL(root->left,val);
    }
    else if(val>root->value){
        root->right=insertAVL(root->right,val);
    }
    else{
        return root;
    }

    updateHeight(root);

    int balance=getBalance(root);

    // LL case
    if(balance>1 && val<root->left->value){
        cout<<"LL rotation at node "<<root->value<<endl;
        return rightRotate(root);
    }

    // RR case
    if(balance<-1 && val>root->right->value){
        cout<<"RR rotation at node "<<root->value<<endl;
        return leftRotate(root);
    }

    // LR case
    if(balance>1 && val>root->left->value){
        cout<<"LR rotation at node "<<root->value<<endl;
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if(balance<-1 && val<root->right->value){
        cout<<"RL rotation at node "<<root->value<<endl;
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------------- BST TO AVL CONVERSION ----------------

Node* convertToAVL(Node *root,Node *avlRoot){
    if(root==NULL){
        return avlRoot;
    }

    convertToAVL(root->left,avlRoot);
    convertToAVL(root->right,avlRoot);

    avlRoot=insertAVL(avlRoot,root->value);

    return avlRoot;
}

// ---------------- SEARCH WITH PATH ----------------

bool searchAVL(Node *root,int val){
    if(root==NULL){
        cout<<"ID not found"<<endl;
        return false;
    }

    cout<<root->value<<" ";

    if(root->value==val){
        cout<<endl<<"ID found"<<endl;
        return true;
    }

    if(val<root->value){
        return searchAVL(root->left,val);
    }
    else{
        return searchAVL(root->right,val);
    }
}

// ---------------- PREDECESSOR AND SUCCESSOR ----------------

void findPredecessorSuccessor(Node *root,int key){
    Node *pre=NULL;
    Node *suc=NULL;
    Node *curr=root;

    while(curr!=NULL){
        if(curr->value==key){
            if(curr->left!=NULL){
                Node *temp=curr->left;
                while(temp->right!=NULL){
                    temp=temp->right;
                }
                pre=temp;
            }

            if(curr->right!=NULL){
                Node *temp=curr->right;
                while(temp->left!=NULL){
                    temp=temp->left;
                }
                suc=temp;
            }

            break;
        }
        else if(key<curr->value){
            suc=curr;
            curr=curr->left;
        }
        else{
            pre=curr;
            curr=curr->right;
        }
    }

    if(curr==NULL){
        cout<<"ID does not exist. ";

        // pre and suc are the closest values on either side
    }

    if(pre!=NULL){
        cout<<"Predecessor: "<<pre->value<<endl;
    }
    else{
        cout<<"No predecessor"<<endl;
    }

    if(suc!=NULL){
        cout<<"Successor: "<<suc->value<<endl;
    }
    else{
        cout<<"No successor"<<endl;
    }
}

// ---------------- COUNT IDS IN A RANGE ----------------

int countRange(Node *root,int L,int R){
    if(root==NULL){
        return 0;
    }

    if(root->value<L){
        return countRange(root->right,L,R);
    }

    if(root->value>R){
        return countRange(root->left,L,R);
    }

    return 1+countRange(root->left,L,R)+countRange(root->right,L,R);
}

// ---------------- AVL DELETION ----------------

Node* minValNode(Node *root){
    Node *curr=root;

    while(curr->left!=NULL){
        curr=curr->left;
    }

    return curr;
}

Node* deleteAVL(Node *root,int val){
    if(root==NULL){
        return root;
    }

    if(val<root->value){
        root->left=deleteAVL(root->left,val);
    }
    else if(val>root->value){
        root->right=deleteAVL(root->right,val);
    }
    else{
        // node with no child or one child
        if(root->left==NULL || root->right==NULL){
            Node *temp;

            if(root->left!=NULL){
                temp=root->left;
            }
            else{
                temp=root->right;
            }

            if(temp==NULL){
                delete root;
                return NULL;
            }
            else{
                *root=*temp;
                delete temp;
            }
        }
        else{
            // node with two children
            Node *temp=minValNode(root->right);

            root->value=temp->value;

            root->right=deleteAVL(root->right,temp->value);
        }
    }

    updateHeight(root);

    int balance=getBalance(root);

    // LL case
    if(balance>1 && getBalance(root->left)>=0){
        cout<<"LL rotation at node "<<root->value<<endl;
        return rightRotate(root);
    }

    // LR case
    if(balance>1 && getBalance(root->left)<0){
        cout<<"LR rotation at node "<<root->value<<endl;
        root->left=leftRotate(root->left);
        return rightRotate(root);
    }

    // RR case
    if(balance<-1 && getBalance(root->right)<=0){
        cout<<"RR rotation at node "<<root->value<<endl;
        return leftRotate(root);
    }

    // RL case
    if(balance<-1 && getBalance(root->right)>0){
        cout<<"RL rotation at node "<<root->value<<endl;
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------------- TRAVERSALS ----------------

void postorder(Node *root){
    if(root==NULL){
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout<<root->value<<" ";
}

void printBalance(Node *root){
    if(root==NULL){
        return;
    }

    printBalance(root->left);
    cout<<root->value<<" : "<<getBalance(root)<<endl;
    printBalance(root->right);
}

// ---------------- MAIN ----------------

int main(){
    int ids[]={75,40,90,25,60,85,110,15,30,55,65};

    Node *bstRoot=NULL;

    for(int i=0;i<11;i++){
        bstRoot=insertBST(bstRoot,ids[i]);
    }

    cout<<"Converting BST to AVL..."<<endl;

    Node *avlRoot=NULL;
    avlRoot=convertToAVL(bstRoot,avlRoot);

    cout<<"Height after conversion: "<<getHeight(avlRoot)<<endl;

    cout<<endl<<"Search path:"<<endl;
    searchAVL(avlRoot,55);

    cout<<endl<<"Predecessor and successor:"<<endl;
    findPredecessorSuccessor(avlRoot,60);

    cout<<endl<<"IDs in range [30,90]: ";
    cout<<countRange(avlRoot,30,90)<<endl;

    // insert additional IDs
    int newIDs[]={58,62,70,20,10};

    cout<<endl<<"Inserting new IDs:"<<endl;

    for(int i=0;i<5;i++){
        avlRoot=insertAVL(avlRoot,newIDs[i]);
    }

    // delete IDs one by one
    int deleteIDs[]={75,25,40};

    cout<<endl<<"Deleting IDs:"<<endl;

    for(int i=0;i<3;i++){
        avlRoot=deleteAVL(avlRoot,deleteIDs[i]);
    }

    cout<<endl<<"Final postorder traversal:"<<endl;
    postorder(avlRoot);

    cout<<endl<<endl<<"Balance factor of every node:"<<endl;
    printBalance(avlRoot);

    return 0;
}
