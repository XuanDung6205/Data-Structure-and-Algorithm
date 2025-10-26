#include <bits/stdc++.h>
using namespace std;

int N;

struct Status{
	vector<vector<string>> ans_BoardChess;
};

void CreateMatrix(vector<vector<char>> &Board){
	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j){
			Board[i][j] = '.';
		}
	}
}
// kiểm tra đường dọc
bool checkFirstLine(pair<int,int> posNeedCheck, vector<vector<char>> &Board){
	for(int i=0; i<N; i++){
		if(Board[i][posNeedCheck.second] == 'Q')
			return true; //không hợp lệ
	}
	return false; //  hợp lệ
}

// kiểm tra đường ngang
bool checkSecondLine(pair<int,int> posNeedCheck, vector<vector<char>> &Board){
	for(int i=0; i<N ;i++){
		if(Board[posNeedCheck.first][i] == 'Q')
			return true; //không hợp lệ
	}
	return false; //  hợp lệ
}

// kiểm tra đường chéo trái sang phải
bool checkThirdLine(pair<int,int> posNeedCheck, vector<vector<char>> &Board){
	if(posNeedCheck.first > posNeedCheck.second){
		posNeedCheck.first -= posNeedCheck.second;
		posNeedCheck.second = 0;
	}else{
		posNeedCheck.second -= posNeedCheck.first;
		posNeedCheck.first = 0;
	}
	while(posNeedCheck.first<N && posNeedCheck.second<N){
		if(Board[posNeedCheck.first][posNeedCheck.second]=='Q')
			return true; // không hợp lệ
		posNeedCheck.first++;
		posNeedCheck.second++;
	}
	return false; // hợp lệ
}

// kiểm tra đường chéo trái sang phải
bool checkLastLine(pair<int,int> posNeedCheck, vector<vector<char>> &Board){
	while(posNeedCheck.first>0 && posNeedCheck.second<N-1){
		posNeedCheck.first--;
		posNeedCheck.second++;
	}
	while(posNeedCheck.first<N && posNeedCheck.second>=0){
		if(Board[posNeedCheck.first][posNeedCheck.second]=='Q')
			return true;
		posNeedCheck.first++;
		posNeedCheck.second--;
	}
	return false;
}

void Record(vector<vector<char>> &Board, vector<string> &ans_pos){
	string S = "";
	for(int i=0;i<N;i++){
		for(int j=0;j<N;j++){
			S += Board[i][j];
			S += " ";
		}
		S += "\n";
	}
	ans_pos.emplace_back(S);
}

void print(vector<vector<char>> &Board){
	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j){
			cout << Board[i][j] << ' ';
		}
		cout <<endl;
	}
	cout << endl;
}

int main(){
	cin >> N;
	vector<vector<char>> Board(N,vector<char>(N));
	CreateMatrix(Board);
	// để in ra màn hình vị trí Q trên bàn cờ
	vector<string> ans_pos; 
	// để lưu lại vị trí đã hợp lệ trước đó, có thể truyền vào hàm để kiểm tra vị tri khác
	vector<pair<int,int>> posToVector; 
	//stack chính để vận hành
	stack<pair<int,int>> BackTracking;
	// Khởi tạo
	BackTracking.push(make_pair(0,0));
	while(BackTracking.size()>0){
		pair<int,int> cur = BackTracking.top();
		bool flag = false;
		while(cur.second<N && cur.first<N){
			// kiểm tra đường dọc
			if(checkFirstLine(cur,Board)) {
				cur.second++;
				continue;
			}
			// kiểm tra đường ngang
			if(checkSecondLine(cur,Board)) {
				cur.second++;
				continue;
			}
			// kiểm tra đường chéo trái sang phải
			if(checkThirdLine(cur,Board)) {
				cur.second++;
				continue;
			}
			// kiểm tra đường chéo phải sang trái
			if(checkLastLine(cur,Board)) {
				cur.second++;
				continue;
			}
			flag =true;
			break;
		}
		if(cur.first==0 && cur.second>=N) break;
		if(flag){
			Board[cur.first][cur.second] = 'Q';
			BackTracking.pop();
			BackTracking.push(cur);
			posToVector.emplace_back(cur);
			cur.first++;
			cur.second = 0;
			BackTracking.push(cur);
		}else if(cur.first >= N){
			BackTracking.pop();
			pair<int,int> tmp = BackTracking.top();
			Board[tmp.first][tmp.second] = '.';
			tmp.second++;
			BackTracking.pop();
			BackTracking.push(tmp);
			posToVector.pop_back();
		}else if(cur.second >= N && BackTracking.size()>0){
			BackTracking.pop();
			posToVector.pop_back();
			pair<int,int> tmp = BackTracking.top();
			Board[tmp.first][tmp.second] = '.';
			tmp.second++;
			BackTracking.pop();
			BackTracking.push(tmp);
		}
		if(posToVector.size()==N){
			Record(Board,ans_pos);
		}
		// cout << posToVector.size() <<endl;
		// print(Board);
	}
	cout <<"ANS: " <<ans_pos.size()<<endl;
	for (auto x : ans_pos){
		cout << x << endl;
	}
}