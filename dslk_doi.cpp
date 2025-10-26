#include <bits/stdc++.h>
using namespace std;

struct Node{
	int number;
	struct Node* pNext;
	struct Node* pPrev;
};

struct LList{
	struct Node* Head;
	struct Node* Tail;
};

typedef struct Node* NODE;

NODE makeNode(int x){
	NODE node = new Node();
	node->number = x;
	node->pNext = nullptr;
	node->pPrev = nullptr;
	return node;
}

void print(LList &LL){
	NODE tmp = LL.Head;
	while(tmp!=nullptr){
		cout << tmp->number<<" ";
		tmp = tmp->pNext;
	}
	cout <<endl;
}

void print2(LList &LL){
	NODE tmp = LL.Tail;
	while(tmp!=nullptr){
		cout << tmp->number<<" ";
		tmp = tmp->pPrev;
	}
	cout <<endl;
}

int count(LList &LL){
	NODE tmp = LL.Head;
	int cnt = 0;
	while(tmp!=nullptr){
		tmp = tmp->pNext;
		cnt++;
	}
	return cnt;
}

void addFirst(LList &LL, int x){
	NODE node = makeNode(x);
	if(LL.Head==nullptr){
		LL.Head = LL.Tail = node;
		return;
	}
	node->pNext = LL.Head;
	LL.Head->pPrev = node;
	LL.Head = node;
}

void addLast(LList &LL, int x){
	NODE node = makeNode(x);
	if(LL.Head==nullptr){
		LL.Head = LL.Tail = node;
		return;
	}
	LL.Tail->pNext = node;
	node->pPrev = LL.Tail;
	LL.Tail = node;
}

void addBetween(LList &LL, int x, int pos){
	if(pos==1){
		addFirst(LL,x);
		return;
	}else if(pos==count(LL)+1){
		addLast(LL,x);
		return;
	}else if(pos<1 || pos>count(LL)){
		cout <<"Invalid position !\n";
		return;
	}
	NODE tmp = LL.Head;
	NODE node = makeNode(x);
	int cnt = 1;
	while(cnt < pos-1){
		cnt++;
		tmp=tmp->pNext;
	}
	node->pNext = tmp->pNext;
	node->pPrev = tmp;
	tmp->pNext->pPrev = node;
	tmp->pNext = node;
}

void eraseFirst(LList &LL){
	if(LL.Head==nullptr||LL.Head->pNext==nullptr){
		LL.Head = LL.Tail = nullptr;
		return;
	}
	NODE node = LL.Head;
	LL.Head = LL.Head->pNext;
	LL.Head->pPrev = nullptr;
	delete node;
}

void eraseLast(LList &LL){
	if(LL.Head==nullptr||LL.Head->pNext==nullptr){
		LL.Head = LL.Tail = nullptr;
		return;
	}
	NODE node = LL.Tail;
	LL.Tail = LL.Tail->pPrev;
	LL.Tail->pNext = nullptr;
	delete node;
}

void eraseBetween(LList &LL, int pos){
	if(pos==1){
		eraseFirst(LL);
		return;
	}else if(pos==count(LL)){
		eraseLast(LL);
		return;
	}else if(pos<1 || pos>count(LL)){
		cout << "Invalid position !\n";
		return;
	}
	NODE node = LL.Head;
	int cnt = 1;
	while(cnt < pos-1){
		cnt++;
		node = node->pNext;
	}
	NODE tmp = node->pNext;
	node->pNext = tmp->pNext;
	tmp->pNext->pPrev = node;
	delete tmp;
}

void findAdd(LList &LL, int x){
	int key, pos = 1; cin >> key;
	NODE node = LL.Head;
	while(node!=nullptr){
		if(node->number==key){
			addBetween(LL,x,pos);
			return;
		}
		pos++;
		node = node->pNext;
	}
	addLast(LL,x);
}

bool findErase(LList &LL){
	int key,pos = 1; cin >> key;
	NODE node = LL.Head;
	while(node != nullptr){
		if(node->number == key){
			eraseBetween(LL,pos);
			return true;
		}
		pos++;
		node = node->pNext;
	}
	return false;
}

void clear(LList &LL){
	NODE tmp;
	while(LL.Head!=nullptr){
		tmp = LL.Head;
		LL.Head = LL.Head->pNext;
		delete tmp;
	}
}

void eraseAllSameNode(LList &LL, int key){
	NODE node = LL.Head;
	while(node != nullptr){
		if(node->number==key){
			int pos = 0;
			NODE tmp = node;
			NODE old = nullptr;
			while(tmp!=nullptr){
				pos++;
				tmp = tmp->pPrev;
			}
			if(node->pNext != nullptr){
				old = node->pNext;
				eraseBetween(LL,pos);
				node = old;
				continue;
			}else if(node->pPrev != nullptr){
				old = node->pPrev;
				eraseBetween(LL,pos);
				node = old;
			}
		}	
		node = node->pNext;
	}
}

void menu() {
    cout << "\n=== MENU ===\n";
    cout << "1. Thêm phần tử vào đầu\n";
    cout << "2. Thêm phần tử vào cuối\n";
    cout << "3. Thêm phần tử vào vị trí bất kỳ\n";
    cout << "4. Xóa phần tử ở đầu\n";
    cout << "5. Xóa phần tử ở cuối\n";
    cout << "6. Xóa phần tử tại vị trí bất kỳ\n";
    cout << "7. Tìm và thêm phần tử sau số cho trước\n";
    cout << "8. Tìm và xóa phần tử cho trước\n";
    cout << "9. Xóa tất cả phần tử có giá trị bằng nhau\n";
    cout << "10. In danh sách từ đầu tới cuối\n";
    cout << "11. In danh sách từ cuối về đầu\n";
    cout << "12. Xoá toàn bộ danh sách\n";
    cout << "13. Thoát\n";
    cout << "Lựa chọn của bạn: ";
}

int main(){
	LList LL;
	LL.Head = LL.Tail = nullptr;
	int choice, value, pos, key;

    do {
        menu();
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Nhập giá trị cần thêm vào đầu: ";
                cin >> value;
                addFirst(LL, value);
                break;
            case 2:
                cout << "Nhập giá trị cần thêm vào cuối: ";
                cin >> value;
                addLast(LL, value);
                break;
            case 3:
                cout << "Nhập giá trị và vị trí cần thêm: ";
                cin >> value >> pos;
                addBetween(LL, value, pos);
                break;
            case 4:
                eraseFirst(LL);
                cout << "Đã xóa phần tử đầu tiên.\n";
                break;
            case 5:
                eraseLast(LL);
                cout << "Đã xóa phần tử cuối cùng.\n";
                break;
            case 6:
                cout << "Nhập vị trí cần xóa: ";
                cin >> pos;
                eraseBetween(LL, pos);
                break;
            case 7:
                cout << "Nhập giá trị cần thêm và số trước nó: ";
                cin >> value;
                findAdd(LL, value);
                break;
            case 8:
                if(findErase(LL)) cout << "Đã xóa thành công.\n";
                else cout << "Không tìm thấy giá trị cần xóa.\n";
                break;
            case 9:
                cout << "Nhập giá trị cần xóa tất cả các phần tử giống nhau: ";
                cin >> key;
                eraseAllSameNode(LL, key);
                break;
            case 10:
                cout << "Danh sách từ đầu tới cuối: \n";
                print(LL);
                break;
            case 11:
                cout << "Danh sách từ cuối về đầu: \n";
                print2(LL);
                break;
            case 12:
                cout << "Xoá Toàn Bộ Danh Sách.\n";
                clear(LL);
                break;
            case 13:
            	cout <<"Thoát chương trình\n";
            	break;
            default:
                cout << "Lựa chọn không hợp lệ, vui lòng chọn lại!\n";
        }
    } while(choice != 13);
    clear(LL);
    return 0;
}