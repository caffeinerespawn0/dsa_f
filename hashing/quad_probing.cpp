//quadratic probing
#include<iostream>
using namespace std;
const int SIZE=11; 
struct Node{
    int seat; 
}; 
Node table[SIZE]; 
int status[SIZE]; //0=free /empty, 1 occupied 
int hashFunction(int seat){
    //for quadratic: (i^2+h)mod(table size)
    //initial probe=0 
    return seat % SIZE; 

}
float loadFactor(){
    //determines how full our hash table is: 
    int count=0; 
    for(int i=0;i<SIZE;i++){
        if(status[i]==1){
            count++; 
        }
    }
    return float(count)/SIZE; 
}

void insert(int seat){
    int start=hashFunction(seat); 
    int index=start;  //updated w every iteration 
    int probes=0;  
    if(loadFactor()>0.5){
        cout<<"Rehash needed"<<endl;
        return;  
    }
    while(status[index]!=0){
        probes++; 
        //recalculate
        index=(probes*probes+start)%SIZE; 
        if(probes>=SIZE){  //base case to check max attempts 
            cout<<"No available seats "<<endl; 
            return;  
        }
    }
    table[index].seat=seat; 
    status[index]=1; 
}
int main(){ 
    insert(86); 
    insert(84); 
    insert(33); 
    insert(72);
    insert(71); 
    insert(66); 
    insert(89); 
    for(int i=0;i<SIZE;i++){
      if(status[i]==1){
        cout<<table[i].seat<<endl;
    }
    else{
        cout<<"Empty"<<endl;
    }

    }
}