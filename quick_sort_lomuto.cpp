#include <bits/stdc++.h>
using namespace std;

void quick_sort(vector<int> &qs,int l, int r){
	if(l>=r) return;
	int j=l-1,pivot=r;
	for(int i=l;i<=pivot;i++){
		if(qs[i]<=qs[pivot]){
			j++;
			swap(qs[i],qs[j]);
		}
	}
	quick_sort(qs,l,j-1);
	quick_sort(qs,j+1,r);
}

int main(){
	int n; cin >> n;
	vector<int> qs(n);
	srand(time((NULL)));
	for(int i=0;i<n;i++){
		qs[i]= rand() %100;
		cout <<qs[i]<<" ";
	}
	cout <<endl;
	quick_sort(qs,0,n-1);
	for (int i = 0; i < n; ++i){
		cout << qs[i]<<" ";
	}
}