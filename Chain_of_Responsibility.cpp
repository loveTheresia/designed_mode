#include<iostream>
#include<string>
using namespace std;
//责任链模式

// 定义请求的枚举类型
enum class RequestType:char{QingJia, ZhangXin, Cizhi};


// 定义处理者基类
class AbstractManager {
public:
	void setNext(AbstractManager* next) {
		m_next = next;
	}

	virtual void handleRequest(RequestType type) = 0;
	virtual ~AbstractManager(){}

protected:
	AbstractManager* m_next = nullptr;
};


// 定义具体处理者--派生类
class Manager :public AbstractManager {
public:
	void handleRequest(RequestType type) override {
		switch (type) {
		case RequestType::QingJia:
			cout << "请假：同意，好好休息！！！" << endl;
			break;
		case RequestType::ZhangXin:
			cout << "涨薪：需要向CEO请示一下！！！" << endl;
			m_next->handleRequest(type);
			break;
		case RequestType::Cizhi:
			cout << "辞职：这得询问上级意思！！！" << endl;
			m_next->handleRequest(type);
			break;
		default:
			break;
		}
	}
};

class CEO :public AbstractManager {
public:
	void handleRequest(RequestType type) override {
		switch (type) {
		case RequestType::QingJia:
			cout << "请假：同意，下不为例！！！" << endl;
			break;
		case RequestType::ZhangXin:
			cout << "涨薪：工资给你不少了，给你个购物券吧！！！" << endl;
			break;
		case RequestType::Cizhi:
			cout << "辞职：这得问问我们老板！！！" << endl;
			m_next->handleRequest(type);
			break;
		default:
			break;
		}
	}
};

class Boss :public AbstractManager {
public:
	void handleRequest(RequestType type) override {
		switch (type) {
		case RequestType::QingJia:
			cout << "请假：回去坚守岗位！！！" << endl;
			break;
		case RequestType::ZhangXin:
			cout << "涨薪：钱财乃身外之物！！！" << endl;
			break;
		case RequestType::Cizhi:
			cout << "辞职：巴洛克工作社就是你的家, 这次把你留下, 下次别再提了！！！" << endl;
			break;
		default:
			break;
		}
	}
};

// 设置请求人--客户
class DaCongMing {
public:
	void request(RequestType type, AbstractManager* manager) {
		manager->handleRequest(type);
	}
};

int main() {
	DaCongMing* human = new DaCongMing;
	Boss* boss = new Boss;
	CEO* ceo = new CEO;
	Manager* manager = new Manager;
	ceo->setNext(boss);
	manager->setNext(ceo);

	cout << "========== 大聪明向顶头上司提要求 ==========" << endl;
	human->request(RequestType::QingJia, manager);
	human->request(RequestType::ZhangXin, manager);
	human->request(RequestType::Cizhi, manager);
	cout << " ==========大聪明越级找CEO提要求 ========= " << endl;
	human->request(RequestType::QingJia, ceo);
	human->request(RequestType::ZhangXin, ceo);
	human->request(RequestType::Cizhi, ceo);
	cout << " ==========大聪明直接找BOSS提要求 =========== " << endl;
	human->request(RequestType::QingJia, boss);
	human->request(RequestType::ZhangXin, boss);
	human->request(RequestType::Cizhi, boss);

	delete human;
	delete boss;
	delete ceo;
	delete manager;

	return 0;
}
