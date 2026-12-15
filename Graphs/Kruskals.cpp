#include<iostream>
using namespace std; 
int parent[5]; 
const int V=3; 
int find(int i){
    while(parent[i]!=i){
        i=parent[i]; //checking again w updated i to update as the very original parent 
    }
    return i; 
}
void pairs(int i, int j){
    int a=find(i); 
    int b=find(j); 
    parent[a]=b; 
}
void kruskals(int matrix[V][V]){
    int mst=0; 
    for(int i=0;i<V;i++){
        parent[i]=i; 
    }
    int edge_count=0; 
    while(edge_count<V-1){
        int min=999; 
        int a=-1; 
        int b=-1;
        for(int i=0;i<V;i++){ //picking up min, w every iteration, same as sorting it
            for(int j=i+1;j<V;j++){
                if(find(i)!=find(j) && matrix[i][j]<min){ //do not belong to same league then only 
                    min=matrix[i][j]; 
                    a=i; 
                    b=j; 
                }
            }
        }
        if(a==-1){
            break; 
        }
        pairs(a,b); 
        edge_count++; 
        mst=mst+min; 
    }
    cout<<mst<<endl; 
}
int main(){
    int matrix[3][3] = {
    { 0,   4,  10 },  // Row 0 (u = 0)
    { 999, 0,   2 },  // Row 1 (u = 1)
    { 999, 999, 0 }   // Row 2 (u = 2)
    };
    kruskals(matrix); 
}