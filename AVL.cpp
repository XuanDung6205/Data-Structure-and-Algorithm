#include <bits/stdc++.h>
using namespace std;
// gái gú phù du, waifu bất diệt

struct NODE{
	int data, height;
	struct NODE* pLeft;
	struct NODE* pRight;
};

typedef struct NODE* Node;

Node makeNode(int Data){
	Node node = new NODE();
	node->data = Data;
	node->height = 1;
	node->pLeft = nullptr;
	node->pRight = nullptr;
	return node;
}

void init(Node &root){
	root = nullptr;
}

// hàm này cập nhật lại độ cao cây ngay node vừa xoay
int Height(Node &node){
	if(node == nullptr) return 0;
	node->height = max(Height(node->pLeft),Height(node->pRight))+1;
}

void rotateRight(Node &node){
	Node tmp = node;
	node = node->pLeft;
	tmp->pLeft = node->pRight;
	node->pRight = tmp;
	Height(node);
}

void rotateLeft(Node &node){
	Node tmp = node;
	node = node->pRight;
	tmp->pRight = node->pLeft;
	node->pLeft = tmp;
	Height(node);
}

void rotateLeft_Right(Node &node){
	Node tmp_Rt = node;
	Node tmp_L = node->pLeft;
	Node tmp_LR = node->pLeft->pRight;

	// khối trái
	tmp_L->pRight = tmp_LR->pLeft;

	// khối phải
	tmp_Rt->pLeft = tmp_LR->pRight;

	// khối trung tâm
	tmp_LR->pLeft = tmp_L;
	tmp_LR->pRight = tmp_Rt;
	node = tmp_LR;

	Height(node);
}

void rotateRight_Left(Node &node){
	Node tmp_Rt = node;
	Node tmp_R = node->pRight;
	Node tmp_RL = node->pRight->pLeft;

	// khối phải
	tmp_R->pLeft = tmp_RL->pRight;

	// khối trái
	tmp_Rt->pRight = tmp_RL->pLeft;

	// khối trung tâm
	tmp_RL->pLeft = tmp_Rt;
	tmp_RL->pRight = tmp_R;
	node = tmp_RL;

	Height(node);
}

void getHeight_LR(Node node, int &hL, int &hR){
	hL = 0; hR = 0;
	if(node->pLeft != nullptr)
		hL = node->pLeft->height;
	if(node->pRight != nullptr)
		hR = node->pRight->height;
}

void rebalance_Tree(Node &node){
	Node tmp = node;
	int hL, hR;
	getHeight_LR(node,hL,hR);
	if(hL - hR > 0){ // lệch trái
		tmp = tmp->pLeft;
		getHeight_LR(tmp,hL,hR);
		if(hR > hL){ // LR
			rotateLeft_Right(node);
		}else{ // LL
			rotateRight(node);
		}
	}else{ // lệch phải
		tmp = tmp->pRight;
		getHeight_LR(tmp,hL,hR);
		if(hL > hR){ // RL
			rotateRight_Left(node);
		}else{ // RR
			rotateLeft(node);
		}
	}
}

// hàm này để cập nhật nhanh độ cao khi thêm node mới
void updateHeight(Node &node){
	int hL = 0, hR = 0;
	getHeight_LR(node,hL,hR);
	if(abs(hL-hR)>1) rebalance_Tree(node);
	else node->height = max(hL,hR) + 1;
}

void addNode(Node &cur_node, Node node){
	if(cur_node == nullptr){
		cur_node = node;
		return;
	}
	if(cur_node->data > node->data){
		if(cur_node->pLeft != nullptr){
		 	addNode(cur_node->pLeft,node);
		}else{
			cur_node->pLeft = node;
		}
	}else{
		if(cur_node->pRight != nullptr){
		 	addNode(cur_node->pRight,node);
		}else{
		 	cur_node->pRight = node;
		}
	}
	// cập nhật theo đường đi
	updateHeight(cur_node);
}

// tìm MAX bên trái của node cần xoá
void findMax_Left(Node &node, Node &root){
    if(node->pRight == nullptr){
		root->data = node->data;
		if(node->pLeft != nullptr){
			node->data = node->pLeft->data;
			node->height = 1;
			node->pLeft = nullptr;
		}else node = nullptr;
    }else{
		findMax_Left(node->pRight,root);
		updateHeight(node);
    }
}

void eraseNode(Node &node ,int x){
	if(node == nullptr) return;
	if(node->data ==  x){
		if(node->pLeft==nullptr && node->pRight==nullptr){
			delete node;
			node = nullptr;
			return;
		}else if(node->pLeft == nullptr){
			node = node->pRight;
			node->pRight = nullptr;
			return;
		}else if(node->pRight ==  nullptr){
			node = node->pLeft;
			node->pLeft = nullptr;
			return;
		}else{
			findMax_Left(node->pLeft, node);
		}
	}else if(node->data > x){
		eraseNode(node->pLeft, x);
	}else{
		eraseNode(node->pRight, x);
	}

	// cập nhật lại độ dài theo đường đi
	updateHeight(node);
}

// LNR
void print(Node node){
	if(node == nullptr) return;
	print(node->pLeft);
	cout << node->data <<" " <<node->height<<"\n" ;
	print(node->pRight);
}

int main(){
	Node root;
	init(root);

	// test LL
	// addNode(root,makeNode(60));
	// addNode(root,makeNode(45));
	// addNode(root,makeNode(30));

	// test RR
	// addNode(root,makeNode(80));
	// addNode(root,makeNode(90));
	// addNode(root,makeNode(100));

	// test LR
	// addNode(root,makeNode(50));
	// addNode(root,makeNode(40));
	// addNode(root,makeNode(60));
	// addNode(root,makeNode(30));
	// addNode(root,makeNode(45));
	// addNode(root,makeNode(47));
	// addNode(root,makeNode(33));

	// test RL
	// addNode(root,makeNode(50));
	// addNode(root,makeNode(40));
	// addNode(root,makeNode(60));
	// addNode(root,makeNode(55));
	// addNode(root,makeNode(70));
	// addNode(root,makeNode(54));
	// addNode(root,makeNode(57));

	// test eraseNode
	// addNode(root,makeNode(80));
	// addNode(root,makeNode(90));
	// addNode(root,makeNode(70));
	// addNode(root,makeNode(85));
	// addNode(root,makeNode(75));
	// addNode(root,makeNode(100));
	// addNode(root,makeNode(63));
	// addNode(root,makeNode(200));
	// addNode(root,makeNode(50));
	// addNode(root,makeNode(73));
	// addNode(root,makeNode(79));
	// addNode(root,makeNode(76));

	// eraseNode(root,60);
	// eraseNode(root,57);
	// eraseNode(root,55);
	// eraseNode(root,54);
	// eraseNode(root,50);
	// eraseNode(root,90);
	// eraseNode(root,47);
	// eraseNode(root,70);
	// eraseNode(root,70);
	// eraseNode(root,80);
	// eraseNode(root,73);
		// eraseNode(root,45);
		// eraseNode(root,30);
		// eraseNode(root,60);
	print(root);
}