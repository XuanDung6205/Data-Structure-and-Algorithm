 #include <bits/stdc++.h>
using namespace std;

// cùng quy toàn bộ hàng, cột, box về 1 hướng
bool row[9][9], col[9][9], box[9][9];
int Sudoku[9][9];

int posBox(int x, int y){
    return (x/3)*3+y/3;
}

void onRow(int x, int num){
    // cột thứ x
    row[x][num] = true;
}

void onCol(int y, int num){
    // hàng thứ y
    col[y][num] =  true;
}

void onBox(int x, int y, int num){
    // khối thứ A (0-8)
    int A = posBox(x,y);
    box[A][num] = true;
}

void CreateSudoku(){
    for(int i = 0; i<9;i++){
        for(int j=0;j<9;j++){
            cin >> Sudoku[i][j];
            if(Sudoku[i][j] !=0 ){
                onRow(i,Sudoku[i][j]-1);
                onCol(j,Sudoku[i][j]-1);
                onBox(i,j,Sudoku[i][j]-1);
            }
        }
    }
}

pair<int,int> BestCell(){
    pair<int,int> isBestCell = {make_pair(-1,-1)};
    int bestMax = 0;
    for(int i = 0; i<9;i++){
        for(int j=0;j<9;j++){
            int Max = 0;
            if(Sudoku[i][j]==0){
                for(int k=0;k<9;k++){
                    if(row[i][k] && col[j][k] && box[posBox(i,j)][k])
                        Max++;
                }
            }
            
            if(Max > bestMax){
                bestMax = Max;
                isBestCell = make_pair(i,j);
            }
        }
    }
    return isBestCell;
}

void printSudoku() {
    cout << "-------------------------"<<endl;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if(j%3==0) cout <<"| ";
            cout << Sudoku[i][j] << " ";
        }
        cout <<"|";
        if((i+1)%3!=0) cout <<endl;
        if((i+1)%3==0)
            cout << endl<<"-------------------------"<<endl;
    }
    cout <<endl;
}

void solveSudoku(){
    stack<pair<int,int>> BackTracking;
    while(true){
        bool flag = false;
        pair<int,int> cell = BestCell();
        if(cell.first==-1 || cell.second==-1) break;
        for(int i=0;i<9;i++){
            if(row[cell.first][i]==false && col[cell.second][i]==false 
            && box[posBox(cell.first,cell.second)][i]==false){
                row[cell.first][i] = true;
                col[cell.second][i] = true;
                box[posBox(cell.first,cell.second)][i] = true;
                BackTracking.push(cell);
                Sudoku[cell.first][cell.second] = i+1;
                flag = true;
                break;
            }
        }

        // quay lui
        while(!flag){
            if(BackTracking.size()>0){
                pair<int,int> tmp = BackTracking.top();
                int x = tmp.first, y = tmp.second, value = Sudoku[x][y];
                BackTracking.pop();
                row[x][value - 1] = false;
                col[y][value - 1] = false;
                box[posBox(x, y)][value - 1] = false;
                Sudoku[x][y] = 0;
                for(int num = value; num < 9; num++){
                    if(row[x][num]==false && col[y][num]==false 
                    && box[posBox(x,y)][num]==false){
                        Sudoku[x][y] = num+1;
                        BackTracking.push(make_pair(x,y));
                        row[x][num] = true;
                        col[y][num] = true;
                        box[posBox(x, y)][num] = true;
                        flag = true;
                        break;
                    }
                }
            }else break;                
        }
        
    }
    printSudoku();
}

int main(){
    CreateSudoku();
    solveSudoku();
}