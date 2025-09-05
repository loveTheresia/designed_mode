#include<iostream>
#include<string>
using namespace std;
//原型模式


// 定义父类
class GermaSoldier {
public:
	virtual GermaSoldier* clone() = 0;
	virtual string whoamI() = 0; // 测试函数
	virtual ~GermaSoldier() {}
};

// 定义子类
class Soldier66 : public GermaSoldier {
public:
	GermaSoldier* clone() override{
		// 返回拷贝构造函数克隆的对象指针，默认为浅拷贝（若需拷贝的对象含指针，则需要深拷贝）
		return new Soldier66(*this); 
	}

	string whoamI() override {
		return "我是Soldier66的士兵";
	}
};

class Soldier67 : public GermaSoldier {
public:
	GermaSoldier* clone() override {
		// 返回拷贝构造函数克隆的对象指针，默认为浅拷贝（若需拷贝的对象含指针，则需要深拷贝）
		return new Soldier67(*this);
	}

	string whoamI() override {
		return "我是Soldier67的士兵";
	}
};

int main() {
	GermaSoldier* obj = new Soldier66;
	GermaSoldier* soldier = obj->clone();
	cout << soldier->whoamI() << endl;
	delete(soldier);
	delete(obj);
	obj = new Soldier67;
	soldier = obj->clone();
	cout << soldier->whoamI() << endl;
	delete(soldier);
	delete(obj);
	return 0;
}
