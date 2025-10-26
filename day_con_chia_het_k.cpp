#include <bits/stdc++.h>
using namespace std;

bool check(vector<int> pre, int n, int x, int d){
	int pos =0, f;
	int k =0,z=0;
	for(int i=d;i<n;i++,z++){ // độ dài
		f=pre[i]-pos;
		int q=z;
		for(int j=i+1;j<n;j++,q++){ // so từng khoảng
			int l = pre[j]-pre[q];
			if(abs(f-l)%x==0) return true;
		}
		pos=pre[k++];
	}
	return false;
}

int main(){
	int n,k;
	cin >> n >> k;
	vector<int> A(n),pre(n);
	int S=0;
	for(int i=0;i<n;i++){
		cin >> A[i];
		S+=A[i];
		pre[i]=S;
	}
	bool ans = false;
	for(int i=0;i<n;i++){
		if(check(pre,n,k,i)){
			ans = true;
			break;
		}
	}
	if(ans) cout <<"YES\n";
	else cout <<"NO\n";
}