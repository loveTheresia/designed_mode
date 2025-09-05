#include<iostream>
#include<string>
#include<vector>
using namespace std;
//迭代器模式


// 定义节点
struct Node {
	string name = string();
	Node* next = nullptr;
	Node* prev = nullptr;

	Node(string name): name(name){}
};

// 定义链表， 要遍历的整体
class MyList {
public:
	int m_count = 0;
	Node* m_head = nullptr;
	Node* m_tail = nullptr;

	inline int getCount() { // 内联函数
		return m_count;
	}

	inline Node* head() {
		return m_head;
	}

	inline Node* tail() {
		return m_tail;
	}

	// 将新节点插入在node前，并返回新节点指针
	Node* insert(Node* node, string data) { 
		Node* cur = nullptr;
		if (node == m_head) {  // 当链表为空时,或当插入在头结点以前时
			cur = pushFront(data);
		}
		else {
			cur = new Node(data);
			Node* tmp = node->prev;
			tmp->next = cur;
			cur->prev = tmp;
			cur->next = node;
			node->prev = cur;
			m_count++;
		}
		return cur;
	}

	// 头插法
	Node* pushFront(string data) {
		Node* cur = new Node(data);
		m_count++;
		if (m_head == nullptr) {  // 当链表为空时
			m_head = m_tail = cur;
		}
		else {
			cur->next = m_head;
			m_head->prev = cur;
			m_head = cur;
		}

		return cur;
	}

	// 尾插法
	Node* pushBack(string data) {
		Node* cur = new Node(data);
		m_count++;
		if (m_head == nullptr) {  // 当链表为空时
			m_head = m_tail = cur;
		}
		else {
			cur->prev = m_tail;
			m_tail->next = cur;
			m_tail = cur;
		}
		return cur;
	}
};

// 定义迭代器基类
class Iterator {
public:
	Iterator(MyList* list) {
		m_list = list;
	}

	Node* current() {
		return m_current;
	}

	virtual Node* first() = 0;
	virtual Node* next() = 0;
	virtual bool isDone() = 0;
	~Iterator(){}

protected:
	MyList* m_list = nullptr;
	Node* m_current = nullptr;
};

// 顺序遍历迭代器
class ForwardIterator :public Iterator {
public:
	using Iterator::Iterator;
	Node* first() override {  // 向前遍历
		m_current = m_list->head();
		return m_current;
	}

	Node* next() override { // 向后遍历
		m_current = m_current->next;
		return m_current;	
	}

	bool isDone() override {  // 表示是否完成
		return m_current == m_list->tail()->next;
	}
};


// 逆向遍历迭代器
class ReverseIterator :public Iterator {
public:
	using Iterator::Iterator;
	Node* first() override {  // 向前遍历
		m_current = m_list->tail();
		return m_current;
	}

	Node* next() override { // 向后遍历
		m_current = m_current->prev;
		return m_current;
	}

	bool isDone() override {  // 表示是否完成
		return m_current == m_list->tail()->next;
	}
};

int main() {
	vector<string> nameList{
		"烬", "奎因", "杰克", "福兹·弗", "X·德雷克",
		"黑色玛利亚", "笹木", "润媞", "佩吉万",
		"一美", "二牙", "三鬼", "四鬼", "五鬼",
		"六鬼", "七鬼", "八茶", "九忍","十鬼"
	};

	MyList ls;
	for (int i = 0; i < nameList.size(); i++) {
		ls.pushFront(nameList.at(i)); // 头插法插入
	}

	// 正向遍历
	Iterator* it = new ForwardIterator(&ls);
	cout << "正向遍历检阅开始, 凯多: 同志们辛苦啦~~~~~" << endl;
	for (auto begin = it->first(); !it->isDone(); it->next())
	{
		cout << "   " << it->current()->name << "say: 为老大服务!!! " << endl;
	}
	cout << endl;
	delete it;

	// 反向遍历
	it = new ReverseIterator(&ls);
	cout << "反向遍历检阅开始, 凯多: 同志们辛苦啦~~~~~" << endl;
	for (auto begin = it->first(); !it->isDone(); it->next())
	{
		cout << "   " << it->current()->name << "say: 为老大服务!!! " << endl;
	}
	cout << endl;
	delete it;

	return 0;
}
