#include<iostream>
using namespace std;
const int SIZE=10;  
struct Incident{
    int id; 
    string type; 
    int severity; 
    string location; //assuming coordinate system 
    int time;  
}; 
class IncidentHeap{
    public: 
    Incident heap[SIZE];
    int count; 
    IncidentHeap(){
        count=0; 
    } 
    void heapifyUp(int index){
        //while index is greater than zero keep comparing it to the parent 
        while(index>0){
            int parent=(index-1)/2; 
            if(heap[parent].severity<heap[index].severity){
                swap(heap[parent],heap[index]);
                index=parent;  
            }
            else{
                break; 
            }

        }
    }
    void insertIncident(int i, string type, int s, string l, int t){
        if(count==SIZE){
            cout<<"heap is full "<<endl;
            return; 
        }
        heap[count].id=i; 
        heap[count].type=type; 
        heap[count].severity=s; 
        heap[count].location=l; 
        heap[count].time=t;
        heapifyUp(count); 
        count++;  
    }
    void displayHeap(){
        for(int i=0;i<count;i++){
            cout<<"Details of incident: "<<i+1<<endl; 
            cout<<"ID: "<<heap[i].id<<endl; 
            cout<<"Type: "<<heap[i].type<<endl;
            cout<<"Severity: "<<heap[i].severity<<endl; 
            cout<<"Location: "<<heap[i].location<<endl; 
            cout<<"Time: "<<heap[i].time<<endl;  
        }
    }
    void getHighestPriority(){
        if(count==0){
            cout<<"heap is empty "<<endl; 
            return; 
        }
        cout<<"Details of incident: "<<endl; 
        cout<<"ID: "<<heap[0].id<<endl; 
        cout<<"Type: "<<heap[0].type<<endl;
        cout<<"Severity: "<<heap[0].severity<<endl; 
        cout<<"Location: "<<heap[0].location<<endl; 
        cout<<"Time: "<<heap[0].time<<endl;  
    }
    void heapifyDown(int index){
        int left=2*index+1;
        int right=2*index+2; 
        int best=index; 
        if(left<count && heap[left].severity>heap[best].severity){  //parent should always be greater than its children in heap 
            best=left; 
        }
        if(right<count && heap[right].severity>heap[best].severity){
            best=right; 
        }
        if(best!=index){
            swap(heap[best],heap[index]); 
            heapifyDown(best); 
        }
    }
    //responsible for attending the incident and removing it 
    void attendIncident(){  //
        if(count==0){
            cout<<"no incidents to attend "<<endl; 
        }
        swap(heap[0],heap[count-1]);   //swap with the last incident which is at count-1 (increments count after insertion )
        count--; 
        heapifyDown(0); //compares the root with its children 
    }
    void updateSeverity(int id, int sev){
        for(int i=0;i<count;i++){
            if(heap[i].id==id){
                int old=heap[i].severity; 
                heap[i].severity=sev; 
                if(old < sev){
                    //disturbance in relationship with the parent: 
                    heapifyUp(i); 
                }
                else if(old > sev){
                    //disturbance in relationship with the children: 
                    heapifyDown(i); 
                }
                return; 
            }
        }
    }
    void displayPriorityOrder(){
        //descending priority order
        //since root always has the HIGHEST PRIORITY ONE, 
        IncidentHeap temp;  //stores all the high priority ones  
        temp.count=count; 
        for(int i=0;i<count;i++){
            temp.heap[i]=heap[i]; 
        }
        while(temp.count>0){
            cout<<temp.heap[0].type<<endl; 
            cout<<temp.heap[0].severity<<endl; 
            temp.count--; 
            temp.attendIncident(); //attend incident always put the next highest prioirty one at the root and so 0 would have the highest priority one
        }
    }
}; 