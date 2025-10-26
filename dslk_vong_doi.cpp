#include <bits/stdc++.h>
using namespace std;

struct NODE{
	int data;
	struct NODE* pNext;
	struct NODE* pPrev;
};

typedef struct NODE* Node;

struct LList{
	Node Head, Tail;
};

Node makeNode(int x){
	Node node = new NODE();
	node->data = x;
	node->pNext = nullptr;
	node->pPrev = nullptr;
	return node;
}

void init(LList &LL){
	LL.Head = LL.Tail = nullptr;
}

int print(LList LL){
	Node node = LL.Head;
	if(node ==  nullptr) return -1;
	do{
		cout << node->data <<" ";
		node = node->pNext;
	}while(node != LL.Head);
	cout <<endl;
	node = LL.Tail;
	do{
		cout << node->data <<" ";
		node = node->pPrev;
	}while(node != LL.Tail);
}

int count(LList LL){
	int cnt = 0;
	Node node = LL.Head;
	if(node ==  nullptr) return 0;
	do{
		cnt++;
		node = node->pNext;
	}while(node != LL.Head);
	return cnt;
}

void addFirst(LList &LL, int x){
	Node node = makeNode(x);
	if(LL.Head == nullptr){
		LL.Head = LL.Tail = node;
		node->pNext = node;
		node->pPrev = node;
		return;
	}
	node->pNext = LL.Head;
	node->pPrev = LL.Tail;
	LL.Head->pPrev = node;
	LL.Tail->pNext = node;
	LL.Head = node;
}

void addLast(LList &LL, int x){
	Node node = makeNode(x);
	if(LL.Head == nullptr){
		LL.Head = LL.Tail = node;
		node->pNext = node;
		node->pPrev = node;
		return;
	}
	node->pPrev = LL.Tail;
	node->pNext = LL.Head;
	LL.Tail->pNext = node;
	LL.Head->pPrev = node;
	LL.Tail = node;
}

void addBetween(LList &LL, int pos, int x){
	if(pos == 1){
		addFirst(LL,x);
		return;
	}else if(pos == count(LL)){
		addLast(LL,x);
	}else if(pos<1 || pos> count(LL)){
		cout <<"Vị trí không hợp lệ\n";
		return;
	}else{
		Node node = makeNode(x), tmp = LL.Head;
		int cnt = 1;
		while(cnt < pos-1){
			cnt++;
			tmp = tmp->pNext;
		}
		node->pNext = tmp->pNext;
		tmp->pNext->pPrev = node;
		node->pPrev = tmp;
		tmp->pNext = node;
	}
}

void eraseFirst(LList &LL){
	if(LL.Head == nullptr) return;
	else if(LL.Head->pNext == LL.Head){
		delete LL.Head;
		init(LL);
		return;
	}
	Node tmp = LL.Head;
	LL.Head = LL.Head->pNext;
	LL.Head->pPrev = LL.Tail;
	LL.Tail->pNext = LL.Head;
	delete tmp;
}

void eraseLast(LList &LL){
	if(LL.Head == nullptr) return;
	else if(LL.Head->pNext == LL.Head){
		delete LL.Head;		
		init(LL);
		return;
	}
	Node tmp = LL.Tail;
	LL.Tail = LL.Tail->pPrev;
	LL.Tail->pNext = LL.Head;
	LL.Head->pPrev = LL.Tail;
	delete tmp;
}

void eraseBetween(LList &LL, int pos){
	if(pos == 1){
		eraseFirst(LL);
		return;
	}else if(pos == count(LL)){
		eraseLast(LL);
		return;
	}else if(pos<1 || pos>count(LL)){
		cout <<"Vị trí không hợp lệ\n";
		return;
	}
	int cnt = 1;
	Node tmp = LL.Head;
	while(cnt < pos){
		cnt++;
		tmp = tmp->pNext;
	}
	Node temp = tmp;
	tmp->pPrev->pNext = tmp->pNext;
	tmp->pNext->pPrev = tmp->pPrev;
	tmp->pNext = tmp->pPrev = nullptr;
	delete temp;
}

int getAt(LList LL, int index){
	if(index < 0 || index > count(LL)){
		return -1;
	}
	Node node = LL.Head;
	int cnt = 1;
	while(cnt-1 != index){
		node = node->pNext;
		cnt++;
	}
	return node->data;
}

bool search(LList LL, int key){
	Node node = LL.Head;
	if(node == nullptr) return false;
	do{
		if(node->data == key) return true;
		node = node->pNext;
	}while(node != LL.Head);

	return false;
}

void copy(LList LL, LList &backup){
	init(backup);
	if(LL.Head == nullptr) return;
	Node node = LL.Head;
	do{
		addLast(backup, node->data);
		node = node->pNext;
	}while(node != LL.Head);
}

void clear(LList &LL){
	while( LL.Head != nullptr){
		eraseFirst(LL);
	}
}

int main(){
	LList LL, backup;
	init(LL);
	addFirst(LL,1);
	addFirst(LL,2);
	addFirst(LL,3);
	addFirst(LL,4);
	addLast(LL,5);
	addLast(LL,7);
	addBetween(LL,2,100);
	addBetween(LL,2,200);
	addBetween(LL,4,300);
	// eraseFirst(LL);
	// eraseLast(LL);
	eraseBetween(LL,2);
	if(search(LL,5)) cout <<"YES\n";
	else cout << "NO\n";
	cout<<getAt(LL,3)<<endl;
	print(LL);
	cout <<endl;
	copy(LL,backup);
	print(backup);
	clear(LL);
	
}