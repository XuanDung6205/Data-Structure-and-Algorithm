#include <bits/stdc++.h>
using namespace std;

int main(){
	int n;
	cin >>n;
	vector<int> era;
	for(int i=1;i<n-1;i++){
		era.emplace_back(i+1);
	}
	for(int i=0;i<era.size();i++){
		for(int j=i+1;j<era.size();j++){
			if(era[j]%era[i]==0){
				auto it = era.begin() + j;
				era.erase(it);
			}
		}
	}
	cout << era.size()<<endl;
	for(int i=0;i<era.size();i++) cout << era[i]<<" ";
}