#include <bits/stdc++.h>
using namespace std;

void merge(vector<int> &ms,int l,int r,int &cnt){
	int mid = l+(r-l)/2;
	vector<int> a(ms.begin()+l,ms.begin()+mid+1);
	vector<int> b(ms.begin()+mid+1,ms.begin()+r+1);
	int pos = l,pos_a=0, pos_b=0;
//	int vis =1, CNT=0, S=0;
	while(pos_a<a.size() && pos_b<b.size()){
		if(a[pos_a] > b[pos_b]){
			ms[pos++] = b[pos_b++];
			cnt += a.size() - pos_a;
			// if(vis) S += CNT;
			// S++; vis=0; CNT++;
		}else{
			ms[pos++] = a[pos_a++];
			// if(vis) S += CNT;
			// vis=1;
		}
			
	}
	while(pos_a<a.size()){
		ms[pos++] = a[pos_a++]; 
//		if( pos_a - a.size() > 1) S+=b.size();
	}
	while(pos_b<b.size()) ms[pos++] = b[pos_b++];
//	return S;
}

void merge_sort(vector<int> &ms, int l, int r,int &cnt){
	if(l>=r) return;
	int mid = l+(r-l)/2;
	merge_sort(ms,l,mid,cnt);
	merge_sort(ms,mid+1,r,cnt);
	merge(ms,l,r,cnt);
}

int main(){
	int n,cnt=0; cin >> n;
	srand(time(NULL));
	vector<int> ms(n);
	for(int i=0;i<n;i++){
		ms[i] = rand() % 10;
	}
	for(auto x : ms) cout << x<<" ";
	merge_sort(ms,0,n-1,cnt);
	cout <<endl<<cnt<<endl;
	for(auto x : ms) cout << x<<" ";	
}