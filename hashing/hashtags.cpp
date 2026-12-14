#include<iostream>
#include<string>
#include<algorithm> 
#include<cctype> 
using namespace std; 
const int TABLE_SIZE=10; 
//okay since we have to arrange the same anagrams into one group, incase different string have same keys using two classes
//tagNode: created with every tag 
class TagNode{ 
    public: 
    string hashtag; 
    TagNode *next; 
}; 
//node: groups similar tagNodes together   
class Node{
    public: 
    string key; //for sorted comparison 
    TagNode *head; 
    TagNode *tail; 
    Node *next; 
    Node *orderNext; 
}; 
Node* hashTable[TABLE_SIZE]; //hashtable that can contain nodes within itself
Node* groupHead=NULL; //starting element/group of anagrams 
Node* groupTail=NULL; 
void initializeTable(){
    for(int i=0;i<TABLE_SIZE;i++){
        hashTable[i]=NULL; //points nowhere 
    }
}
string generateKey(string s){
    //lowercase and sort 
    for(int i=0; i<s.length();i++){
        s[i]=tolower(s[i]); 
    }
    sort(s.begin(), s.end()); //sorts the string by receiving the start and end 
    return s; 
}  
//hashKey is to be always generated in the form of numbers 
int hashKey(string s){
    int sum=0; 
    for(int i=0;i<s.length();i++){
        sum+=s[i]; //sum of the string 
    }
    return sum%TABLE_SIZE; 
}
void insert(string hashTag){
    //breaking into steps 
    string key=generateKey(hashTag); 
    int index=hashKey(key); 
    Node *temp=hashTable[index]; //node is stored at the index pretty empty tho 
    while(temp!=NULL && temp->key!=key){ //temp traverses and checks the keys of the existing nodes if any 
        temp=temp->next; 
    }
    TagNode *newTag= new TagNode; 
    newTag->hashtag=hashTag; 
    newTag->next=NULL; 
    //if group already exists: 
    if(temp!=NULL){ 
        temp->tail->next=newTag; 
        temp->tail=newTag; 
    }
    else{
        //if no match was found and temp started at the dead end, we now have a new group 
        Node *newNode= new Node; 
        newNode->key=key; 
        newNode->head=newTag; 
        newNode->tail=newTag; 
        newNode->next=NULL; 
        newNode->orderNext=NULL;
        
        if(hashTable[index]==NULL){
            hashTable[index]=newNode; 
        }
        else{
            Node *p=hashTable[index]; 
            while(p->next!=NULL){
                p=p->next; 
            }
            p->next=newNode; 
        }
        //since a new group is created we update the groupHeads 
        if(groupHead==NULL){
            //first group
            groupHead=newNode; 
            groupTail=newNode; 
        }
        else{
            groupTail->orderNext=newNode; 
            groupTail=newNode; //points to the newly created group; 
        }
}
}
    void display(){
    Node* temp=groupHead;

    while(temp!=NULL) {
        cout<<"[";
        TagNode* p=temp->head;

        while(p!=NULL) {
            cout<<p->hashtag;
            if(p->next!=NULL) {
                cout<<", ";
            }
            p=p->next;
        }

        cout<<"]"<<endl;
        temp=temp->orderNext;
    }
} 
int main() {
    initializeTable(); 
    insert("fun");
    insert("nuf");
    insert("code");
    insert("deco");
    insert("node");

    display();

    return 0;
}