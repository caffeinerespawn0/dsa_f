#include<iostream>
using namespace std; 
int N;
const int MAX=20;  
char board[MAX][MAX]; 
bool isSafe(int row, int col){
    //since we are placing the queens from top to bottom check: 
    //a) the current entire column 
    for(int i=0;i<row;i++){
        if(board[i][col]=='Q'){
            return false; //queen alr in that row/col 0
        }
    }
    //b)check upper left diagonal
    for(int i=row-1, j=col-1;i>=0 && j>=0; i--, j--){
        if(board[i][j]=='Q'){
            return false; 
        }
    }
    //b)check upper right diagonal (know that we would increment our col so j<N)
    for(int i=row-1, j=col+1; i>=0 && j<N; i--, j++){  //above and right movement 
        if(board[i][j]=='Q'){
            return false; 
        }
    }
    return true; //safe af 
}
//1. Lower diagonals aren't checked: Because we place queens from top to bottom. No queens have been placed in the lower rows yet.
//2. Entire row isn't checked: Because our algorithm places exactly one queen per row. When checking a position, that row is still empty.
//3. Column is checked: Because a queen placed in a previous row might already occupy the same column.
//4. Upper diagonals are checked: Because queens in previous rows could attack the current position diagonally.
void initializeBoard(int N){
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                board[i][j]='.'; //empty chars for easy detection and placement 
            }
        }
}

void printBoard()
{
    cout << "[";
    for (int i = 0; i < N; i++)
    {
        cout << "\"";
        for (int j = 0; j < N; j++)
        {
            cout << board[i][j];
        }
        cout << "\"";
        if (i < N - 1)
            cout << ",";
    }
    cout << "]";
}

void solve(int row){
    if(row==N){
        printBoard(); 
        return; 
    }
    //now that we have reached at the end 
    for(int col=0;col<N;col++){
        if(isSafe(row,col)){
            board[row][col]='Q'; 
            solve(row+1); //after that queen is placed the next possibility of queen is checked 
            board[row][col]='.'; //clear the board to explore further possibilities
        }
    }
}
int main(){
    int n; 
    cin>>N; 
    initializeBoard(N);
    solve(0);  
}