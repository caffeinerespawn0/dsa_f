//each patient has a severity score
#include<iostream>
using namespace std; 
//store patient info
const int SIZE=10;  
class Patient{
    public: 
    int severity; 
    int index; //order of arrival 
}; 
Patient heap[SIZE]; 
//since patients would be swapped during heapify conditions 
void swap(Patient &a, Patient &b){ 
    Patient temp=a; 
    a=b; 
    b=temp; 
}
void heapifyDown(Patient heap[], int index){
       int best=index; 
       int left=2*index+1; 
       int right=2*index+2; 
       //for every heapify down function rmr to check the comparison w size
       if(left<SIZE && (heap[best].severity<heap[left].severity || (heap[best].severity==heap[left].severity && heap[left].index < heap[best].index))){
        swap(heap[best],heap[left]); 
        best=left; 
       }
       if(right<SIZE && (heap[best].severity<heap[right].severity || (heap[best].severity==heap[right].severity && heap[right].index < heap[right].index))){
       swap(heap[best],heap[right]); 
       best=right; 
       }
       if(best!=index){
        heapifyDown(heap,index); 
       }
}
void buildHeap(Patient heap[]){
    for(int i=SIZE/2-1;i>=0;i--){
        heapifyDown(heap,i); //compares the last non leaf node's rs with it children 
    }
}
void simulateEr(int severity[], int treatmentOrder[]){
    Patient heap[SIZE]; 
    for(int i=0;i<SIZE;i++){
        heap[i].severity=severity[i]; 
        heap[i].index=treatmentOrder[i]; 
    }
    //once the entire array is filled up then:
    buildHeap(heap);  
    //simulation attends patients
    int heapSize=SIZE; 
    int order=0; 
    while(heapSize>0){
        //moving last element to root 
        treatmentOrder[order++]=heap[0].index;
        
        //swap last element with the root 
        heap[0]=heap[SIZE-1]; 
        heapSize--; 
        heapifyDown(heap, 0); //down calls from the root 
    }
    delete [] heap; 

}