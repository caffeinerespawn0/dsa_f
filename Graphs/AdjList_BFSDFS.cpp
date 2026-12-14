#include<iostream>
using namespace std; 
const int V=5; 
//adjacency list
int adj[V][V]; 
int deg[V]; //tracks neighbours 
void initialGraph(){
    for(int i=0;i<V;i++){
        deg[i]=0; 
    }
}
void addEdge(int u, int v){
    adj[u][deg[u]]=v; //at the end of u's neighbours 
    deg[u]++; 

    adj[v][deg[v]]=u; 
    deg[v]++; 
}
void displayList(){
    for(int i=0;i<V;i++){
        cout<<i<<" --> "; 
        for(int j=0; j<deg[i];j++){
            cout<<adj[i][j]<<" "; 
        }
        cout<<endl; 
    }
}
//since queue header isnt allowed using queue array 
void BFS(int source){
    bool visited[V]; 
    for(int i=0;i<V;i++){
        visited[V]=false; //non visited yet
    }
    int q[V]; 
    int front=0;
    int rear=0; //plane array acting as queue 
    visited[source]=true; 
    q[rear]=source;
    rear++; 
    while(front<rear){
        int u=q[front]; 
        front++; 
        cout<<u<<" "; 
        //input u's unvisited neighbours 
        for(int i=0; i<deg[u];i++){
            int neighbour=adj[u][i]; 
            if(!visited[neighbour]){
                visited[neighbour]=true; 
                q[rear]=neighbour; 
                rear++; 
            }
        }
    }
}
void dfsHelper(int u, bool visited[])
{
    visited[u] = true;
    cout << u << " ";

    for(int j = 0; j < deg[u]; j++)
    {
        int neighbor = adj[u][j];

        if(!visited[neighbor])
        {
            dfsHelper(neighbor, visited);
        }
    }
}
void dfs(int source)
{
    bool visited[V];
    for(int i = 0; i < V; i++)
    {
        visited[i] = false;
    }

    dfsHelper(source, visited);
}
int main()
{
    initialGraph();

    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);

    cout << "Adjacency List:\n";
    displayList();

    cout << "\nBFS from 0: ";
    BFS(0);   // Output: 0 1 2 3 4

    cout << "\nDFS from 0: ";
    dfs(0);   // Output: 0 1 3 4 2

    return 0;
}