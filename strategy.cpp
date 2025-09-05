#include<iostream>
#include<string>
using namespace std;
//策略模式


// 创建策略基类
class AbstractStrategy {
public:
	virtual void fight(bool isfar = false) = 0; // isfar用于判断是远程还是近战攻击
	virtual ~AbstractStrategy(){}
};

// 创建具体策略--子类
class YiDang :public AbstractStrategy {
public:
	void fight(bool isfar = false) override {
		if (isfar)
			cout << "一档的远程攻击！！！" << endl;
		else
			cout << "一档的近战攻击！！！" << endl;
	}
};

class ErDang :public AbstractStrategy {
public:
	void fight(bool isfar = false) override{
		if (isfar)
			cout << "二档的远程攻击！！！" << endl;
		else
			cout << "二档的近战攻击！！！" << endl;
	}
};

class SanDang :public AbstractStrategy {
public:
	void fight(bool isfar = false) override {
		if (isfar)
			cout << "三档的远程攻击！！！" << endl;
		else
			cout << "三档的近战攻击！！！" << endl;
	}
};

class SiDang :public AbstractStrategy {
public:
	void fight(bool isfar = false) override {
		if (isfar)
			cout << "四档的远程攻击！！！" << endl;
		else
			cout << "四档的近战攻击！！！" << endl;
	}
};

class WuDang :public AbstractStrategy {
public:
	void fight(bool isfar = false) override {
		if (isfar)
			cout << "五档的远程攻击！！！" << endl;
		else
			cout << "五档的近战攻击！！！" << endl;
	}
};

// 定义敌人水平的枚举
enum class Level:char{ Easy, Normal, Hard, Experts, Professional };
// 创建使用策略的对象
class Luffy {
public:
	void fight(Level level, bool isfar = false) {
		if (m_strategy != nullptr) {
			delete m_strategy; // 释放已指向的内存块(上一次使用的策略对象)
			m_strategy = nullptr;
		}
		switch (level) {
		case Level::Easy:
			m_strategy = new YiDang;
			break;
		case Level::Normal:
			m_strategy = new ErDang;
			break;
		case Level::Hard:
			m_strategy = new SanDang;
			break;
		case Level::Experts:
			m_strategy = new SiDang;
			break;
		case Level::Professional:
			m_strategy = new WuDang;
			break;
		default:
			break;
		}
		m_strategy->fight(isfar);
	}

	~Luffy() {
		if (m_strategy != nullptr) {
			delete m_strategy;
		}
	}

private:
	AbstractStrategy* m_strategy = nullptr;
};

int main() {
	Luffy* luffy = new Luffy;
	cout << "--- 在香波地群岛遇到了海军士兵: " << endl;
	luffy->fight(Level::Easy);
	cout << "--- 在魔谷镇遇到了贝拉米: " << endl;
	luffy->fight(Level::Normal);
	cout << "--- 在司法岛遇到了罗布·路奇: " << endl;
	luffy->fight(Level::Hard);
	cout << "--- 在德雷斯罗萨遇到了多弗朗明哥: " << endl;
	luffy->fight(Level::Experts);
	cout << "--- 在鬼岛遇到了凯多: " << endl;
	luffy->fight(Level::Professional);

	delete luffy;
	return 0;
}
