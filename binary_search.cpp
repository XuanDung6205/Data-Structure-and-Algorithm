#include <bits/stdc++.h>
using namespace std;

bool binary_search(int A[],int n,int x){
	int l=0,r=n-1;
	while(l<=r){
		int mid = l + (r-l)/2;
		if(A[mid]==x) return true;
		else if(A[mid]>x) r=mid-1;
		else l = mid+1;
	}
	return false;
}

int main(){
	int n,x;
	cin >>n>>x;
	int A[n];
	for(int i=0;i<n;i++) cin >> A[i];
	if(binary_search(A,n,x)) cout <<"Found !";
	else cout << "Not Found !";
}