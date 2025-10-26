#include <bits/stdc++.h>
using namespace std;
// ---- gái gú phù du ---- waifu bất tử ----> :)

typedef long long ll;

int main(){
	ios_base::sync_with_stdio(false);cin.tie(NULL);
	
	int n, w;
	cin >> n >> w;
	vector<pair<int,int>> items; // (w,v)
	vector<vector<int>> dp(n+1, vector<int>(w+1,0));
	for(int i=0;i<n;i++){
		int weight, value; cin >> weight >> value;
		items.emplace_back(make_pair(weight, value));
	}
	for(int i=1;i<=n;i++){ // duyệt qua số lượng items
		for(int j=1;j<=w;j++){ // duyệt qua khối lượng mỗi items
			dp[i][j] = dp[i-1][j];
			if(j >= items[i-1].first){	
				// max(giá trị hiện tại, giá trị khối lượng cần bù trước đó + giá trị vật đang xét)
				dp[i][j] = max(dp[i][j], dp[i-1][j-items[i-1].first]+items[i-1].second);
			}
		}
	}
	for(int i=0;i<=n;i++){
		for(int j=0;j<=w;j++){
			cout << dp[i][j]<<" ";
		}
		cout << endl;
	}
	cout <<"Giá trị lớn nhất có thể lấy là: "<< dp[n][w];
}