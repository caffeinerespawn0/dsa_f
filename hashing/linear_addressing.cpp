//linear probing : finds the next available space  
#include<iostream>
using namespace std; 
const int SIZE=10; 
struct Node{  //structs of unique hastages  
    int ID; //hasVal on the basis of ID  
}; 
int hashval(int ID){
    return ID%SIZE; 
}
Node table[SIZE]; //array of node pointers 
int status[SIZE]; //0: empty, 1 occupied, 2 deleted  

int hashFunction(int key){
    return key%SIZE; 
}

void insert(int id) {
    int index = hashFunction(id);
    int start = index;
    int probes = 0;
    int deletedIndex = -1;

    while(status[index] != 0){
        if(status[index]==1 && table[index].ID==id){
        cout<<"package already exists"<<endl; 
        return; 
        }
        else if(status[index]==2){
            deletedIndex=index; //saving for later use 
        }
        index=(index+1)%SIZE; 
        probes++; 
        if(index==start){
            break; 
        }
    }
    //based on the conditions index would either find a deleted one, or an index w empty space 

    if(deletedIndex != -1) {  //deleted was found (this would be checked if deleted is being reused )
        index = deletedIndex;  //so that a node that was already deleted could be reused 
    }
    else if(status[index] != 0) {
        cout<<"No locker available"<<endl;
        return;
    }

    table[index].ID = id;
    status[index] = 1;

    cout<<"Package inserted at locker "<<index<<endl;
    cout<<"Probes: "<<probes<<endl;
}
//lazy deletion: 
void deletePackage(int id){
    int index=hashFunction(id);
    int start=index;  
    while(status[index]!=0){
        if(status[index]==1 && table[index].ID==id){
            status[index]=2; 
           cout<<"node with id: "<<id<<" has been deleted. "<<endl; 
           return; 
        }
        index=(index+1)%SIZE;
        if(start==index){
            break; 
        }    
    }
    cout<<"Node not found "<<endl; 
}
int main(){
    //array of size 10 
    insert(25); 
    insert(32); 
    insert(42); 
    insert(15); 
    insert(25); 
    for(int i=0;i<10;i++){
        cout<<table[i].ID<<endl; 
    }
    deletePackage(15);  
    deletePackage(25); 

}