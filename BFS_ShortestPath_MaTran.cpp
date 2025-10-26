#include <bits/stdc++.h>
using namespace std;
// n hàng, m cột
int n,m;

struct current{
	int x,y,dist;
	vector<pair<int,int>> tracking;
};

struct Start{
	int x,y;
};

struct End{
	int x,y;
};

vector<vector<int>> CreateMatrix(){
	cin >> n >> m;
	vector<vector<int>> Matrix(n,vector<int>(m));
	for(int i=0;i<n;i++){
		for(int j = 0;j<m;j++){
			cin >> Matrix[i][j];
		}
	}
	return Matrix;
}

void CreatePosition(Start &START, End &END){
	cin >> START.x >> START.y;
	cin >> END.x >> END.y;
}

int Find_Shortest_Path(vector<vector<int>> &Matrix, Start START, End END){
	queue<current> Q;
	vector<vector<int>> tmp_Matrix = Matrix;
	current cur, tmp;
	cur.x = START.x; cur.y = START.y; cur.dist = 0;
	Q.push(cur);
	while(Q.size() > 0){
		cur = Q.front(); Q.pop();
		if(cur.x==END.x && cur.y==END.y){
			Matrix[cur.x][cur.y] = 2;
			for(auto x : cur.tracking){
				tmp_Matrix[x.first][x.second] = 2;
			}
			tmp_Matrix[START.x][START.y] = 3;
			Matrix = tmp_Matrix;
			return cur.dist;
		}
		Matrix[cur.x][cur.y] = 2;
		// vị trí trên pos
		if(cur.y-1>=0 && Matrix[cur.x][cur.y-1]==1){
			tmp = cur;
			tmp.dist++;
			tmp.y--;
			tmp.tracking.emplace_back(make_pair(tmp.x,tmp.y));
			Q.push(tmp);
		}
		// vị trí dưới pos
		if(cur.y+1<n && Matrix[cur.x][cur.y+1]==1){
			tmp = cur;
			tmp.dist++;
			tmp.y++;
			tmp.tracking.emplace_back(make_pair(tmp.x,tmp.y));
			Q.push(tmp);
		}
		// vị trí bên trái pos
		if(cur.x-1>=0 && Matrix[cur.x-1][cur.y]==1){
			tmp = cur;
			tmp.dist++;
			tmp.x--;
			tmp.tracking.emplace_back(make_pair(tmp.x,tmp.y));
			Q.push(tmp);
		}
		// vị trí bên phải pos
		if(cur.x+1<m && Matrix[cur.x+1][cur.y]==1){
			tmp = cur;
			tmp.dist++;
			tmp.x++;
			tmp.tracking.emplace_back(make_pair(tmp.x,tmp.y));
			Q.push(tmp);
		}
	}
	Matrix = tmp_Matrix;
	return -1;
}

void print(vector<vector<int>> &Matrix){
	for(int i=0;i<n;i++){
		for(int j = 0;j<m;j++){
			cout << Matrix[i][j]<< " ";
		}
		cout <<"\n";
	}
}

int main(){
	Start START;
	End END;
	vector<vector<int>> Matrix;
	Matrix = CreateMatrix();
	CreatePosition(START,END);
	cout <<Find_Shortest_Path(Matrix,START,END)<<endl;
	print(Matrix);
}