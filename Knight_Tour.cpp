#include <bits/stdc++.h>
using namespace std;

typedef vector<vector<int>> vec;

struct Cell{
	vec visited;
	Cell(int n){
		vec tmp(n,vector<int>(n,0));
		visited = tmp;
	}
};

int n;

typedef vector<vector<Cell>> vecCell;

vec Board;
vecCell Mark;

void init(int n){
	Board = vec(n,vector<int>(n,0));
	Mark = vecCell(n, vector<Cell>(n,Cell(n)));
}

void print(){
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			cout << Board[i][j] <<"  ";
		}
		cout << endl;
	}
	cout <<endl;
}

// chọn nước đi tiếp theo tối ưu nhất có thể
pair<int,int> bestCell(int x, int y){
	pair<int,int> pos  = {-1,-1};
	int bestMax = n+1;
	vector<pair<int,int>> move = {{-2,-1},{-2,1},{-1,-2},{1,-2},{-1,2},{1,2},{2,-1},{2,1}}; 
	for(int i=0;i<8;i++){
		// tìm kiếm bước đi tiếp theo từ bức hiện tại x, y
		int x1 = move[i].first + x, y1 = move[i].second + y;
		int option = 0;
		// kiểm tra bước tiếp theo
		if(x1>=0&&x1<n && y1>=0&&y1<n && Board[x1][y1]==0 && Mark[x][y].visited[x1][y1]==0){
			for(int j=0;j<8;j++){
				int x2 = x1+move[j].first;
				int y2 = y1+move[j].second;
				if(x2>=0&&x2<n && y2>=0&&y2<n && Board[x2][y2]==0){
					option++;
				}
			}
			if(option < bestMax){
				bestMax = option;
				pos = make_pair(x1,y1);
			}
		}
	}
	return pos;
}

pair<int,int> nerf_bestCell(int x, int y){
    vector<pair<int,int>> move = {{-2,-1},{-2,1},{-1,-2},{1,-2},{-1,2},{1,2},{2,-1},{2,1}}; 
    vector<pair<int,int>> validMoves;
    
    for(int i = 0; i < 8; i++){
        // Tìm kiếm bước đi hợp lệ từ bước hiện tại x, y
        int x1 = move[i].first + x, y1 = move[i].second + y;
        if(x1 >= 0 && x1 < n && y1 >= 0 && y1 < n && Board[x1][y1] == 0 && Mark[x][y].visited[x1][y1] == 0){
            validMoves.push_back({x1, y1});
        }
    }

    if(!validMoves.empty()){
        // Chọn ngẫu nhiên một bước đi hợp lệ
        int randomIndex = rand() % validMoves.size();
        return validMoves[randomIndex];
    }

    return {-1, -1};
}


void clearVisited(int x, int y){
	vec tmp(n,vector<int>(n,0));
	Mark[x][y].visited = tmp;
}

int main(){
	cin >> n;
	init(n);
	int f,s; cin >> f >> s;
	stack<pair<int,int>> BackTracking;
	BackTracking.push({f,s});
	Board[f][s] = BackTracking.size();
	int cnt = 0;
	while(BackTracking.size() != n*n && cnt < 100000){
		int x = BackTracking.top().first;
		int y = BackTracking.top().second;
		pair<int,int> nextCell = bestCell(x,y);
		int x1 = nextCell.first, y1 = nextCell.second;
		if(x1 != -1){
			Mark[x][y].visited[x1][y1] = 1;
			BackTracking.push({x1,y1});
			Board[x1][y1] = BackTracking.size();
		}else{
			BackTracking.pop();
			clearVisited(x,y);
			Board[x][y] = 0;
		}
		cnt++;
	}
	cout << cnt<<endl;
	print();
}