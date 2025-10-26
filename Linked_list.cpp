#include <bits/stdc++.h>
using namespace std;

struct Node{
	int number;
	Node* pNext;
};

typedef struct Node* node;

node setNode(int num){
	node a = new struct Node();
	a->number = num;
	a->pNext = nullptr;
	return a;
}

int length(node LList){
	int cnt = 0;
	for(node tmp = LList; tmp !=nullptr; tmp = tmp->pNext){
		cnt++;
	}
	
	return cnt;
}

void insertLast(node &LList, int x){
	node a = setNode(x);
	node tmp = LList;
	if(LList == nullptr){
		LList = a;
		return;
	}
	while(tmp->pNext != nullptr){
		tmp = tmp->pNext;
	}
	tmp->pNext = a;
}

void insertFirst(node &LList, int x){
	node a = setNode(x);
	if(LList == nullptr){
		LList = a;
		return;
	}
	a->pNext = LList;
	LList = a;
}

void insertSomewhere(node &LList){
	cout <<"\nNhap vi tri giua 1 va "<<length(LList)+1<<": ";
	int pos,x; cin >> pos;
	if(pos <=0 || pos > length(LList)+1){
		cout <<"\nVi tri khong hop le !";
		return;
	}
	cout << "\nNhap gia tri can chen: ";
	cin >> x;
	if(pos == 1) insertFirst(LList,x);
	else if(pos == length(LList)+1) insertLast(LList,x);
	else{
		node a = setNode(x);
		node tmp = LList;
		int cnt = 1;
		for(tmp; cnt<pos-1 ; tmp = tmp->pNext){
			cnt++;
		}
		a->pNext = tmp->pNext;
		tmp->pNext = a;
	}
}

void eraseLast(node &LList){
	if(LList == nullptr) return;
	else if(LList->pNext == nullptr){
		LList = nullptr;
		return;
	}
	int len = length(LList), cnt = 1;
	node tmp = LList;
	for(tmp; cnt < len-1; tmp = tmp->pNext){
		cnt++;
	}
	delete tmp->pNext;
	tmp->pNext = nullptr;
}

void eraseFirst(node &LList){
	if(LList == nullptr) return;
	node tmp = LList;
	LList = LList->pNext;
	delete tmp;
}

void eraseSomewhere(node &LList){
	cout <<"\nNhap vi tri giua 1 va "<<length(LList)<<" can xoa: ";
	int pos, cnt = 1; cin >> pos;
	node tmp = LList;
	if(pos <=0 || pos > length(LList)){
		cout <<"\nVi tri khong hop le !";
		return ;
	}else if(tmp == nullptr) return;
	else if(tmp->pNext == nullptr || pos==1){
		eraseFirst(LList);
		return;
	}
	else if(pos == length(LList)){
		eraseLast(LList);
		return;
	} 
	while(--pos && pos > 1){
		tmp = tmp->pNext;
	}
	node del = tmp->pNext;
	tmp->pNext = tmp->pNext->pNext;
	delete del;
}

void search(node LList){
	cout <<"\nNhap phan tu can tim kiem: ";
	int x, cnt = 1; cin >> x;
	for(node tmp = LList; tmp != nullptr; tmp = tmp->pNext){
		if(tmp->number == x){
			cout <<"\nTim thay phan tu "<<x<<" tai vi tri "<<cnt;
			return;
		}
		cnt++;
	}
	cout <<"\nKhong tim thay phan tu "<<x;
}

void sortIncrease(node &LList){
	for(node i = LList; i != nullptr; i = i->pNext){
		for(node j = i->pNext; j != nullptr;j = j->pNext){
			if(j->number < i->number){
				swap(i->number, j->number);
			}
		}
	}
	cout <<"\nDa sap xep phan tu tang dan (nhan 8 de kiem tra)";
}

void sortDecrease(node &LList){
	for(node i = LList; i != nullptr; i = i->pNext){
		for(node j = i->pNext; j != nullptr;j = j->pNext){
			if(j->number > i->number){
				swap(i->number, j->number);
			}
		}
	}
	cout <<"\nDa sap xep phan tu giam dan (nhan 8 de kiem tra)";
}

void print(node LList){
	cout <<endl;
	for(node tmp = LList; tmp != nullptr; tmp = tmp->pNext){
		cout << tmp->number<<" ";
	}
}

int main(){
	node LList = nullptr;
	int option = 12;
	do{
		cout<<"\n---------------menu--------------"<<endl;
		cout <<"nhap 1 de them phan tu vao dau danh sach"<<endl;
		cout <<"nhap 2 de them phan tu vao cuoi danh sach"<<endl;
		cout <<"nhap 3 de them phan tu vao vi tri bat ki"<<endl;
		cout <<"nhap 4 de xoa phan tu o dau danh sach"<<endl;
		cout <<"nhap 5 de xoa phan tu o cuoi danh sach"<<endl;
		cout <<"nhap 6 de xoa phan tu o vi tri bat ki"<<endl;
		cout <<"nhap 7 de in ra so luong phan tu trong danh sach"<<endl;
		cout <<"nhap 8 de in ra phan tu trong danh sach"<<endl;
		cout <<"nhap 9 de sap xep tang dan cac phan tu trong danh sach"<<endl;
		cout <<"nhap 10 de sap xep giam dan cac phan tu trong danh sach"<<endl;
		cout <<"nhap 11 de tim kiem phan tu trong danh sach"<<endl;
		cout <<"Nhap 12 de ket thuc chuong trinh"<<endl;
		cin >> option;
		switch(option){
			int x;
			case 1:
				cout <<"\nNhap phan tu can chen vao dau danh sach: ";
				cin >> x;
				insertFirst(LList, x);
				break;
			case 2:
				cout <<"\nNhap phan tu can chen vao cuoi danh sach: ";
				cin >> x;
				insertLast(LList,x);
				break;
			case 3: insertSomewhere(LList); break;
			case 4:
				eraseFirst(LList);
				cout <<"\nDa xoa phan tu o dau danh sach (nhan 8 de kiem tra)";
				break;
			case 5:
				eraseLast(LList);
				cout <<"\nDa xoa phan tu o cuoi danh sach (nhan 8 de kiem tra)";
				break;
			case 6: eraseSomewhere(LList); break;
			case 7:
				cout <<"\nDanh sach co "<<length(LList)  <<" phan tu";
				break;
			case 8: print(LList); break;
			case 9: sortIncrease(LList); break;
			case 10: sortDecrease(LList); break;
			case 11: search(LList); break;
			case 12: break;
		}
	}while(option!=12);
	cout <<"\nHUONG TRINH KET THUC !";
}