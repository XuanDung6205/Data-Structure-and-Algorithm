#include <bits/stdc++.h>
using namespace std;

void quick_sort(vector<int> &qs,int l,int r){
	if(l>=r) return;
	int i=l-1,j=r+1,pivot=qs[l];
	while(i<j){
		do{
			i++;
		}while(qs[i]<pivot);
		do{
			j--;
		}while(qs[j]>pivot);

		if(i<j){
			swap(qs[i],qs[j]);
		}
	}
	quick_sort(qs,l,j); // j là vị trí cuối cùng có giá trị lớn hơn hoặc bằng pivot (giới hạn i<j)
	quick_sort(qs,j+1,r);
}

int main(){
	int n; cin >> n;
	vector<int> qs(n);
	srand(time(NULL));
	for(int i=0;i<n;i++){
		cin >> qs[i];
	//	qs[i]= rand()%10;
		cout << qs[i]<<" ";
	}
	cout <<endl;
	quick_sort(qs,0,n-1);
	for (int i = 0; i < n; ++i){
		cout << qs[i]<<" ";
	}
}
