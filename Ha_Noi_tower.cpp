#include <bits/stdc++.h>
using namespace std;
// gái gú phù du, waifu bất diệt

void chuyen(char f, char s, int n){
	cout << "Di chuyển đĩa thứ "<<n<<" từ cột "<< f <<" sang cột "<<s<<"\n";
}

void HaNoiTower(char src, char mid, char des, int n){
	if(n == 1){
		chuyen(src,des,n);
	}else{
		HaNoiTower(src,des,mid,n-1);
		chuyen(src,des,n);
		HaNoiTower(mid,src,des,n-1);
	}
}

int main(){
	int n; cin >> n;
	char cot1 = 'A', cot2 = 'B', cot3 = 'C';
	HaNoiTower(cot1, cot2, cot3, n);
}