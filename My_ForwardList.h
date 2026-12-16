#pragma once
#include<stdexcept>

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

	// Конструктор заполнения: создает n узлов со значением value
	ForwardList(size_t n, const T& value = T()) : first(nullptr) {
		if (n == 0)
			return;
		first = new Node(value, nullptr);
		Node* cur = first;

		for (size_t i = 1; i < n; i++) {
			Node* tmp = new Node(value, nullptr);
			cur->next = tmp;
			cur = tmp;
		}
	}

	// Конструктор копирования (глубокое копирование всех узлов)
	ForwardList(const ForwardList& other) : first(nullptr) {
		if (other.first == nullptr)
			return;
		// Копируем первый узел
		first = new Node(other.first->data, nullptr);
		Node* new_cur = first;

		// Проходим по остальным узлам списка other
		Node* other_cur = other.first->next;
		while (other_cur != nullptr) {
			Node* tmp = new Node(other_cur->data, nullptr);
			new_cur->next = tmp;
			new_cur = tmp;
			other_cur = other_cur->next;
		}
	}
	// Оператор присваивания 
	ForwardList& operator=(const ForwardList& other) {
		if (this != &other) {
			ForwardList copy(other); // создаем полную копию правого списка

			// Вручную меняем указатели first местами
			Node* tmp = first;
			first = copy.first;
			copy.first = tmp;
		} 
		return *this;
	}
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

	class iterator {
		Node* cur;
		friend class ForwardList;
	public:
		iterator(Node* node = nullptr) : cur(node) {}

		T& operator*() {
			if (cur == nullptr) {
				throw std::out_of_range("Dereferencing end iterator");
			}

			return cur -> data;
		}
		T* operator->() {
			if (cur == nullptr) {
				throw std::out_of_range("Accessing member of end iterator");
			}

			return &(cur->data);
		}

		iterator& operator++() {
			if (cur == nullptr) {
				throw std::out_of_range("Incrementing end iterator");
			}
			cur = cur->next;
			return *this;
		}
		iterator operator++(int) {
			if (cur == nullptr) {
				throw std::out_of_range("Incrementing end iterator");
			}
			iterator copy(*this);
			cur = cur->next;
			return copy;
		}

		friend bool operator!=(const iterator& it1, const iterator& it2) {
			return it1.cur != it2.cur;
		}

		friend bool operator==(const iterator& it1, const iterator& it2) {
			return it1.cur == it2.cur;
		}
		
	};
	iterator begin() const {
		return iterator(first);
	}

	iterator end() const {
		return iterator(nullptr);
	}
	iterator insert_front(const T& value) {
		first = new Node(value, first);
		return iterator(first);
	}

	// Вставка нового узла ПОСЛЕ узла, на который указывает prev
	iterator insert_after(iterator prev, const T& value) {
		if (prev.cur == nullptr)
			throw std::out_of_range("Cannot insert after end iterator");

		Node* next_node = prev.cur->next;
		Node* tmp = new Node(value, next_node);
		prev.cur->next = tmp;

		return iterator(tmp);
	}

	// Удаление первого элемента списка
	iterator erase_front() {
		if (first == nullptr)
			throw std::out_of_range("List is empty");

		Node* next_node = first->next;
		delete first;
		first = next_node;

		return iterator(first);
	}

	iterator erase_after(iterator prev) {
		if (prev.cur == nullptr || prev.cur->next == nullptr)
			throw std::out_of_range("Nothing to erase after this iterator");

		Node* tmp = prev.cur->next;// узел, который будем удалять
		prev.cur->next = tmp->next;// перекидываем связь через удаляемый узел
		delete tmp;
		
		return iterator(prev.cur->next);// возвращаем итератор на следующий после удаленного
	}

	// Слияние отсортированного списка other в текущий отсортированный список
// Время: O(n), Дополнительная память: O(1)
	void merge(ForwardList& other) {
		// Если передали сам список или второй список пуст — делать нечего
		if (this == &other || other.first == nullptr) {
			return;
		}
		// Если текущий список пуст, просто забираем все узлы у other за O(1)
		if (first == nullptr) {
			first = other.first;
			other.first = nullptr;
			return;
		}

		Node dummy; // Фиктивный узел на стеке (требует конструктор по умолчанию Node())
		Node* tail = &dummy;

		Node* l1 = first;
		Node* l2 = other.first;

		// Один проход по обоим спискам с перенаправлением указателей
		while (l1 != nullptr && l2 != nullptr) {
			if (l1->data <= l2->data) {
				tail->next = l1;
				l1 = l1->next;
			}
			else {
				tail->next = l2;
				l2 = l2->next;
			}
			tail = tail->next;
		}

		// Прицепляем оставшийся хвост непустого списка
		if (l1 != nullptr) {
			tail->next = l1;
		}
		else {
			tail->next = l2;
		}

		// Обновляем голову текущего списка и «опустошаем» второй,
		// чтобы деструктор other не удалил перенесенные узлы
		first = dummy.next;
		other.first = nullptr;
	}
};


	