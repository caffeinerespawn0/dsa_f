#include<iostream>
using namespace std;
//handpicks the minimum value from existing values
const int V=3; 
int minDistance(int dist[], bool visited[]){
    int min=999; 
    int index=-1; 
    for(int i=0;i<V;i++){
        if(visited[i]==false && dist[i]<min){
            min=dist[i]; 
            index=i; 
        }
    }
    return index; 
}
void display(int dist[], int V){
    for(int i=0;i<V;i++){
        cout<<dist[i]<<" "; 
    }
} 
void dijkstra(int matrix[V][V], int source){
    //declare distances and bool arrays: 
    int dist[V]; //shortest distance to reach to every node from the source 
    bool visited[V]; 
    for(int i=0;i<V;i++){
        dist[i]=999; 
        visited[i]=false;
    } 
    dist[source]=0;
    for(int i=0;i<V-1;i++){
    int u=minDistance(dist, visited);
    if(u==-1){
        break; //stop early if no node remains 
    } 
    visited[u]=true;
    for(int j=0;j<V;j++){  //traverse along all the neighbours of u - row of u
        if(!visited[j] && matrix[u][j]!=999 && dist[u]!=999 && dist[u]+matrix[u][j]<dist[j]){
            dist[j]=dist[u]+matrix[u][j]; 
        }
    }
    }
    display(dist, V); 
}

int main(){
    int matrix[3][3]{
        {0,4,10}, 
        {999,0,2},
        {999,999,0}
    };
    dijkstra(matrix, 0);  
}