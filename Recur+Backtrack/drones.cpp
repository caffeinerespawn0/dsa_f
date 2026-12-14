#include<iostream> 
using namespace std; 
int weight[5]={4,2,6,3,5}; 
int cost[5]={3,2,5,4,3};
//validitity checker that checks all the constraints 
bool valid(int path[], int len){
    int w=0; //total weight
    int b=0; //total cost 
    int i; 
    for(i=0;i<len; i++){
        w=w+weight[path[i]]; 
        b=b+cost[path[i]]; 
    }
    if(i>0){
        //then only compare with the prev elements
        int diff=weight[path[i]]-weight[path[i+1]];
        if(diff>3 || diff<-3){  //difference of consecutive weights: atmost 3
            return false; 
        }
    }
    if(w>15 || b>14){
        return false; 
    }
    bool p3=false;
    bool p4=false;
    //check the path array if it has BOTH 3 and 4 (not allowed jbtw), then declare false 
    for(int i=0;i<len;i++){
        if(path[i]==2){  //0 based indexing 
            p3=true;
        }
        if(path[i]==3){
            p4=true; 
        }
    }
    if(p3 && p4){
        return false; 
    }
    return true; //valid combination 
}
//canonical --> basic concept, swap and check the validity, if the validity after swap is true you reject the original combination and adapt the new one 
bool canonical(int path[], int len){
    for(int i=0;i<len-1;i++){
        if(path[i+1]<path[i]){  //alphabetically sorting 
            int temp=path[i]; 
            path[i]=path[i+1]; 
            path[i+1]=temp; 
            bool ok= valid(path, len); 

            //arrange back 
            temp=path[i]; 
            path[i]=path[i+1]; 
            path[i+1]=temp;
            if(ok){
                return false; //that current combo is false and we need to adapt the new one 
            }  
        }
    }
    return true;
}
void generate(int path[],bool used[],int len,int w,int b) {

    if(len>0 && canonical(path,len)) {
        int totalw=0,totalb=0;

        for(int i=0;i<len;i++) {
            cout<<"P"<<path[i]+1<<" ";
            totalw+=weight[path[i]];
            totalb+=cost[path[i]];
        }

        cout<<" Weight: "<<totalw;
        cout<<" Battery: "<<totalb<<endl;
    }

    for(int i=0;i<5;i++) {
        if(!used[i]) {
            if(w+weight[i]>15 || b+cost[i]>14) {
                continue; //skips current iteration and moves to next 
            }
            if(len>0) {
                int diff=weight[i]-weight[path[len-1]];
                if(diff>3 || diff<-3) {
                    continue;
                }
            }
            if(i==2 && used[3]==true || i==3 && used[2]==true){
                continue; //this ensures that if parcel 3 is there we dont include 4 and vice versa 
            }
            used[i]=true;
            path[len]=i;
            generate(path,used,len+1,w+weight[i],b+cost[i]);
            used[i]=false;
        }
    }
}

int main() {
    int path[5];
    bool used[5]={false,false,false,false,false};

    generate(path,used,0,0,0);

    return 0;
}
