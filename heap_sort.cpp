#include <bits/stdc++.h>
using namespace std;

void max_heap(vector<int> &hs, int n, int father){
	int l = 2*father+1, r = 2*father+2;
	int max = father;
	if(l<n && hs[l]>hs[max]) max = l;
	if(r<n && hs[r]>hs[max]) max = r;
	if(max != father){
		swap(hs[father],hs[max]);
		max_heap(hs,n,max);
	}
}

void heap_sort(vector<int> &hs,int n){
	for(int i=n/2-1;i>=0;i--){ // xây cấu trúc max heap
		max_heap(hs,n,i);
	}
	for(int i=n-1;i>=0;i--){
		swap(hs[0],hs[i]);
		max_heap(hs,i,0);
	}
}

int main(){
	int n; cin >> n;
	vector<int> hs(n);
	for(int i=0;i<n;i++) cin >> hs[i];
	heap_sort(hs,n);
	for(int i=0;i<n;i++) cout<< hs[i]<<" ";
}