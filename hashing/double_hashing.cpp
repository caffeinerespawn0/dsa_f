//double hashing
#include<iostream>
using namespace std;
const int SIZE=11; 
struct Node{
    int vC; //vaultCode 
};
Node table[SIZE]; 
int status[SIZE]; //0 empty 1 occupied 

int hashFunction1(int vC){
    return vC%SIZE; 
}

int hashFunction2(int vC){
    return 8-(vC%8); 
}
void insert(int vC){
    int start=hashFunction1(vC); 
    int step=hashFunction2(vC);
    int index=start; 
    int probes=0; 

    while(status[index]!=0){
        probes++; 
        if(probes>=SIZE){
            cout<<"no available space "<<endl; 
            return; 
        }
        index=(start+probes*step)%SIZE; 
    }
    table[index].vC=vC; 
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
        cout<<table[i].vC<<endl;
    }
    else{
        cout<<"Empty"<<endl;
    }

    }
}