#include <bits/stdc++.h>
using namespace std;

struct Node{
	int number;
	struct Node* pNext;
};

typedef struct Node* node;

struct LList{
	node Head, Tail;
};

node makeNode(int num){
	node NODE = new Node();
	NODE->number = num;
	NODE->pNext = NODE;
	return NODE;
}

int count(LList LL){
	node tmp = LL.Head;
	int Sum = 0;
	if(tmp==nullptr) return 0;
	do{
		Sum++;
		tmp=tmp->pNext;
	}while(tmp!=LL.Head);
	return Sum;
}

void addFirst(LList &LL, int x){
	node n = makeNode(x);
	if(LL.Head == nullptr){
		LL.Head = LL.Tail = n;
		return;
	}
	n->pNext = LL.Head;
	LL.Head = n;
	LL.Tail->pNext = n;
}

void addLast(LList &LL, int x){
	node n = makeNode(x);
	if(LL.Head==nullptr){
		LL.Head = LL.Tail = n;
		return;
	}
	LL.Tail->pNext = n;
	LL.Tail = n;
	LL.Tail->pNext = LL.Head;
}

void addBetween(LList &LL){
	int pos; cin >> pos;
	int x; cin >> x;
	node n = makeNode(x);
	if(pos < 1 || pos > count(LL)){
		cout << "Invalid position !\n";
		return;
	}
	if(pos == 1) addFirst(LL, x);
	else if(pos == count(LL)) addLast(LL, x);
	else{
		node tmp = LL.Head;
		int cnt = 1;
		while(cnt != pos-1){
			tmp = tmp->pNext;
			cnt++;
		}
		n->pNext = tmp->pNext;
		tmp->pNext = n;
	}
}

void find_Insert(LList &LL){
	int x, key; cin >> x >> key;
	node n = makeNode(x);
	node tmp = LL.Head;
	if(LL.Head==nullptr){
		addLast(LL,x);
		return;
	}
	
	do{
		if(tmp->number == key){
			if(tmp == LL.Head){
				n->pNext = LL.Head;
				LL.Tail->pNext = n;
				LL.Head = n;
			}else if(tmp == LL.Tail){
				LL.Tail->pNext = n;
				n->pNext = LL.Head;
				LL.Tail = n;
			}else{
				n->pNext = tmp->pNext;
				tmp->pNext = n;
			}
			return;
		}
		tmp= tmp->pNext;
	}while(tmp != LL.Head);
	addLast(LL,x);
}

void eraseFirst(LList &LL){
	if(LL.Head==nullptr) return;
	else if(LL.Head == LL.Head->pNext){
		delete LL.Head;
		LL.Head = LL.Tail = nullptr;
		return;
	}
	node tmp = LL.Head;
	LL.Tail->pNext = LL.Head->pNext;
	LL.Head = LL.Head->pNext;
	delete tmp;
}

void eraseLast(LList &LL){
	if(LL.Head == nullptr) return;
	else if(LL.Head == LL.Head->pNext){
		delete LL.Head;
		LL.Head = LL.Tail = nullptr;
		return;
	}
	node tmp = LL.Head;
	while(tmp->pNext != LL.Tail){
		tmp = tmp->pNext;
	}
	tmp->pNext = LL.Head;
	delete LL.Tail;
	LL.Tail = tmp;
}

void find_Erase(LList &LL){
	int key; cin >> key;
	node tmp = LL.Head;
	if(LL.Head == nullptr) return;
	if(key == LL.Head->number) {
		eraseFirst(LL);
		return;
	}else if(key == LL.Tail->number){
		eraseLast(LL);
		return;
	}
	do{
		tmp = tmp->pNext;
	}while(tmp->pNext->number != key && tmp != LL.Head);
	if(tmp->pNext->number == key){
		node a = tmp->pNext;
		tmp->pNext = a->pNext;
		delete a;
	}
}



bool Check(LList LL){
	bool flag = false;
	node tmp = LL.Head;
	if(LL.Head == nullptr) return flag;
	tmp = tmp->pNext;
	while(tmp != LL.Head && tmp != nullptr){
		tmp = tmp->pNext;
	}
	return tmp == LL.Head;
}

void reverse_LL(LList &LL){
	if(LL.Head == nullptr) return;
	node back = nullptr;
	node curr = LL.Head;
	node tmp = LL.Head->pNext;
	do{
		tmp = curr->pNext; // tránh mất danh sách
		curr->pNext = back; // trỏ ngược lại phía sau
		back = curr; // di chuyển back lên
		curr = tmp; // di chuyển curr lên
	}while(curr != LL.Head);
	LL.Head = back;
	LL.Tail = curr;
	LL.Tail->pNext = LL.Head;
}

void print(LList LL){
	node tmp = LL.Head;
	if(tmp==nullptr) return;
	do{
		cout << tmp->number<<" ";
		tmp = tmp->pNext;
	}while(tmp != LL.Head);
	cout <<endl;
}

int main(){
	srand(time(NULL));
	LList LL;
	LL.Head = LL.Tail = nullptr;
	for(int i=0;i<10;i++){
		addLast(LL, rand()%100);
	}
	// for(int i=0;i<5;i++){
	// 	addFirst(LL,i+1);
	// }
	// for(int i=0;i<10;i++){
	// 	addLast(LL,i+1);
	// }
//	addBetween(LL);
//	find_Insert(LL);
//	eraseFirst(LL);
//	eraseLast(LL);
//	find_Erase(LL);
	// reverse_LL(LL);
	print(LL);
	// if(Check(LL)) cout <<"YES\n";
	// else cout <<"NO\n";
}
