#pragma once

template <class T>
class ForwardList{
	struct Node{
		T data{};
		Node* next=nullptr;
		
		Node() {}
		Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {}
	};
	Node* first=nullptr;
	
public:
	ForwardList() {}
	
	bool empty() const{
		return first==nullptr;
	}
	
	void clear(){
		Node* cur = first;
		while(cur!=nullptr){
			Node* tmp = cur->next;
			delete cur;
			cur=tmp;
		}
		first=nullptr;
	}
	~ForwardList(){
		clear();
	}
	
	// Вставка нового узла в самое начало за O(1)
	void insert_front(const T& value){
		Node* tmp=new Node(value, first);
		first=tmp;
	}
};


	