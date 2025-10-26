#include <bits/stdc++.h>
using namespace std;
// ---- gái gú phù du ---- waifu bất tử ----> :)

typedef long long ll;

// con trái 2i+1, con phải 2i+2

void heapifyDownAtIndex(deque<pair<int,int>> &Priority_Queue, int index){
	if(index >= Priority_Queue.size()) return;
	int smallest = index, len = Priority_Queue.size(); // giả sử ban đầu nhỏ nhất là index;
	int leftChild = index*2+1;
	int rightChild = index*2+2;

	if(leftChild<len && Priority_Queue[smallest].second > Priority_Queue[leftChild].second){
		smallest = leftChild;
	}
	if(rightChild<len && Priority_Queue[smallest].second > Priority_Queue[rightChild].second){
		smallest = rightChild;
	}
	if(smallest != index){
		swap(Priority_Queue[index],Priority_Queue[smallest]);
		heapifyDownAtIndex(Priority_Queue, smallest);
	}
}

void heapifyDown(deque<pair<int,int>> &Priority_Queue){
	int len = Priority_Queue.size();
	for(int i=len/2-1;i>=0;i--){
		heapifyDownAtIndex(Priority_Queue, i);
	}
}

int main(){
	// n đỉnh, m cạnh, đỉnh bắt đầu, đỉnh kết thúc
	int n, m, start,end;
	cin >> n >> m >>start >> end;

	// đỉnh bắt đầu từ 1 -- đỉnh, khoảng cách
	vector<vector<pair<int,int>>> peaks(n+1); 
	deque<pair<int,int>> Priority_Queue;
	int maxVal = 0;
	for(int i=0;i<m;i++){
		int p1, p2, d; // đỉnh 1, đỉnh 2, khoảng cách
		cin >> p1 >> p2 >> d;
		maxVal = max(maxVal, d);
		peaks[p1].emplace_back(make_pair(p2,d));
	}

	vector<int> peakChecked(n+1, 0); // đánh dấu các đỉnh đã đi qua
	vector<int> dist(n+1, INT_MAX); // giả  sử đường đi ban đầu của các đỉnh là vô cực
	vector<int> trace(n+1, -1); // ghi lại đường đi

	// khởi tạo giá trị ban đầu
	Priority_Queue.push_back(make_pair(start,0)); //đỉnh ban đầu có khoảng cách 0
	dist[start] = 0; // đường đi từ đỉnh đến chính nó là 0

	bool isFound = false; // biến kiểm tra đỉnh end đã tìm được hay chưa
	while(Priority_Queue.size() > 0){
		pair<int,int> peakChosen = Priority_Queue.front(); // lấy phần tử đầu tiên của min heap
		Priority_Queue.pop_front(); // xoá phần tử đầu tiên sau khi lấy
		int currentPeak = peakChosen.first, dis = peakChosen.second;
		peakChecked[currentPeak] = 1;
		cout << "\n🟢 Đang xét đỉnh: " << currentPeak << " với khoảng cách: " << dis << endl;
		
		for(int i=0;i<peaks[currentPeak].size();i++){
			pair<int,int> currentIndexPeak = peaks[currentPeak][i];
			
			if(peakChecked[currentIndexPeak.first] == 1) continue;
			cout << "   🔍 Kiểm tra đỉnh kề: " << currentIndexPeak.first
             << " (k/c hiện tại: " << dist[currentIndexPeak.first] 
             << ", k/c mới nếu đi qua " << currentPeak << ": " << dis + currentIndexPeak.second << ")" << endl;

			if(dis+currentIndexPeak.second < dist[currentIndexPeak.first]){ 
				dist[currentIndexPeak.first] = dis+currentIndexPeak.second;
				cout << "   ✅ Cập nhật khoảng cách đỉnh " << currentIndexPeak.first  
                 << " thành " << dist[currentIndexPeak.first ] << endl;

				// cập nhật lại đỉnh tạm để thêm vào hàng đợi, tránh gây thay đổi dữ liệu gốc
				currentIndexPeak.second+=dis;
				Priority_Queue.push_back(currentIndexPeak);
				cout << "   📥 Thêm " << currentIndexPeak.first  
                 << " vào hàng đợi với khoảng cách " << currentIndexPeak.second << endl;
                trace[currentIndexPeak.first] = currentPeak;
				heapifyDown(Priority_Queue); // heap lại hàng đợi khi thêm
			}
		}
		
		heapifyDown(Priority_Queue); // heap lại hàng đợi

		cout << "📦 Hàng đợi sau khi heapify: ";
	    for (auto x : Priority_Queue)
	        cout << "(" << x.first << ", " << x.second << ") ";
	    cout << endl;
	}
	cout << "Đường đi nối theo đỉnh:" <<endl;
	cout <<endl;
	for(int i =1;i<=n;i++){
		cout << trace[i] <<" ";
	}
}