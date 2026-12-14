#include<iostream>
using namespace std;
const int V=5;
//node for adjacency list
struct Node{
    int vertex;
    Node* next;
};
Node* adj[V];
//initialize graph
void initialGraph(){
    for(int i=0;i<V;i++){
        adj[i]=NULL;
    }
}
//insert neighbour at the END of linked list
void addNeighbour(int u, int v){
    Node* newNode=new Node;
    newNode->vertex=v;
    newNode->next=NULL;

    if(adj[u]==NULL){
        adj[u]=newNode;
    }
    else{
        Node* temp=adj[u];

        while(temp->next!=NULL){
            temp=temp->next;
        }

        temp->next=newNode;
    }
}

void addEdge(int u, int v){
    addNeighbour(u,v);
    addNeighbour(v,u);
}

//display adjacency list
void displayList(){
    for(int i=0;i<V;i++){
        cout<<i<<" --> ";

        Node* temp=adj[i];

        while(temp!=NULL){
            cout<<temp->vertex<<" ";
            temp=temp->next;
        }

        cout<<endl;
    }
}

//BFS using array as queue
void BFS(int source){
    bool visited[V];

    for(int i=0;i<V;i++){
        visited[i]=false;
    }

    int q[V];
    int front=0;
    int rear=0;

    visited[source]=true;
    q[rear]=source;
    rear++;

    while(front<rear){
        int u=q[front];
        front++;

        cout<<u<<" ";

        Node* temp=adj[u];

        while(temp!=NULL){
            int neighbour=temp->vertex;

            if(!visited[neighbour]){
                visited[neighbour]=true;
                q[rear]=neighbour;
                rear++;
            }

            temp=temp->next;
        }
    }
}

//DFS helper
void dfsHelper(int u, bool visited[]){
    visited[u]=true;
    cout<<u<<" ";

    Node* temp=adj[u];

    while(temp!=NULL){
        int neighbour=temp->vertex;

        if(!visited[neighbour]){
            dfsHelper(neighbour,visited);
        }

        temp=temp->next;
    }
}

//DFS
void dfs(int source){
    bool visited[V];

    for(int i=0;i<V;i++){
        visited[i]=false;
    }

    dfsHelper(source,visited);
}

int main(){
    initialGraph();

    addEdge(0,1);
    addEdge(0,2);
    addEdge(1,3);
    addEdge(1,4);

    cout<<"Adjacency List:"<<endl;
    displayList();

    cout<<"BFS from 0: ";
    BFS(0);

    cout<<endl;

    cout<<"DFS from 0: ";
    dfs(0);

    return 0;
}
