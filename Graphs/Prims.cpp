#include<iostream>
using namespace std; 
const int V=5; 
void prims(int matrix[V][V]){
    int edge_count; 
    bool visited[V]; 
    int mst=0;
    for(int i=0;i<V;i++){
        visited[i]=false; 
    }
    visited[0]=true; //can start from anywhere for simplicity, starting from 0 
    edge_count=0; 
    cout<<"Edge"<<" - "<<"Weight"<<endl;
    while(edge_count<V-1){
        int min=999; 
        int x=-1; 
        int y=-1; 
        for(int i=0;i<V;i++){
            if(visited[i]){  //check only if its marked as being visited
                for(int j=0; j<V;j++){
                    if(!visited[j] && matrix[i][j]!=999 && matrix[i][j]<min){ 
                        min=matrix[i][j]; 
                        x=i; 
                        y=j; 
                    }
                }
            }
        }
        //after every edge pick up 
        if(y==-1){
            cout<<"Graph is disconnected"<<endl; 
            return; 
        }
        edge_count++; 
        mst=mst+min; 
        visited[y]=true; 
        cout<<x<<" - "<<y<<" : "<<min<<endl;
    }
    cout<<"minimum cost: "<<mst<<endl; 
}
int main()
{
    int matrix[V][V]={
        {0, 4, 10, 999, 999},
        {4, 0, 2, 999, 7},
        {10, 2, 0, 999, 999},
        {999, 999, 999, 0, 999},
        {999, 7, 999, 999, 0}
    };

    prims(matrix);

    return 0;
}