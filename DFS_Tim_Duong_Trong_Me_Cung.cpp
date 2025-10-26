#include <bits/stdc++.h>
using namespace std;
// n hàng, m cột
int n,m;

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

bool FindPath(vector<vector<int>> &Matrix, Start START, End END){
	stack<pair<int,int>> Stack;
	Stack.push(make_pair(START.x,START.y));
	int cnt = 0;
	while(Stack.size() > 0){
		pair<int,int> pos = Stack.top(); Stack.pop();
		if(pos.first == END.x && pos.second == END.y) {
			Matrix[pos.first][pos.second] = 2;
			return true;
		}
		Matrix[pos.first][pos.second] = 2;
		// vị trí trên pos
		if(pos.second-1>=0 && Matrix[pos.first][pos.second-1]==1){
			Stack.push(make_pair(pos.first,pos.second-1));
		}
		// vị trí dưới pos
		if(pos.second+1<n && Matrix[pos.first][pos.second+1]==1){
			Stack.push(make_pair(pos.first,pos.second+1));
		}
		// vị trí bên trái pos
		if(pos.first-1>=0 && Matrix[pos.first-1][pos.second]==1){
			Stack.push(make_pair(pos.first-1,pos.second));
		}
		// vị trí bên phải pos
		if(pos.first+1<m && Matrix[pos.first+1][pos.second]==1){
			Stack.push(make_pair(pos.first+1,pos.second));
		}
	}
	return false;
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
	if(FindPath(Matrix,START,END)) cout <<"YES\n";
	else cout << "NO\n";
	print(Matrix);
}