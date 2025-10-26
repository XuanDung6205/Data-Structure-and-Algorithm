#include <bits/stdc++.h>
using namespace std;

void merge(vector<int> &ms,int l, int r){
	int mid = (r+l)/2;
	int pos = l;
	vector<int> a(ms.begin()+l,ms.begin()+mid+1),b(ms.begin()+mid+1,ms.begin()+r+1);
	int pos_a =0,pos_b=0;
	while(pos_a<a.size() && pos_b<b.size()){
		if(a[pos_a]<=b[pos_b]) ms[pos++] = a[pos_a++];
		else ms[pos++] = b[pos_b++]; 
	}
	while(pos_a<a.size()) ms[pos++] = a[pos_a++];
	while(pos_b<b.size()) ms[pos++] = b[pos_b++];
}

void merge_sort(vector<int> &ms, int l, int r){
	if(l>=r) return;
	int mid = (l+r)/2;
	merge_sort(ms,l,mid);
	merge_sort(ms,mid+1,r);
	merge(ms,l,r);
}

int main(){
	int n; cin >> n;
	vector<int> ms(n);
	srand(time(NULL));
	for(int i=0;i<n;i++){
		ms[i] = rand()%100;
	}
	merge_sort(ms,0,n-1);
	for(int i=0;i<n;i++) cout << ms[i]<<" ";
}
