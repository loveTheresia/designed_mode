#include<iostream>
using namespace std;
//工厂模式


// 定义一个父类--抽象恶魔果实
class AbstractSmile {
public:
	// 定义接口（纯虚函数）
	virtual void transform() = 0;
	virtual void ability() = 0;
	// 将析构函数设置为虚函数，保证子类在析构时会释放派生类的内存，而不只是释放父类内存
	virtual ~AbstractSmile() {} 
};

// 定义派生类--山羊果实
class SheepSimle: public AbstractSmile {
public:
	void transform() override {
		cout << "变身山羊！！！" << endl;
	}

	void ability() override {
		cout << "释放山羊技能！！" << endl;
	}
};

// 定义派生类--狮子果实
class LionSimle : public AbstractSmile {
public:
	void transform() override {
		cout << "变身狮子！！！" << endl;
	}

	void ability() override {
		cout << "释放狮子技能！！" << endl;
	}
};

// 定义派生类--蝙蝠果实
class BatSimle : public AbstractSmile {
public:
	void transform() override {
		cout << "变身蝙蝠！！！" << endl;
	}

	void ability() override {
		cout << "释放蝙蝠技能！！" << endl;
	}
};

// 定义工厂--工厂类，一个工厂对应一个对象
class AbstractFactory {
public:
	virtual AbstractSmile* createSimle() = 0;
	virtual ~AbstractFactory(){}
};

// 定义山羊果实工厂
class SheepFactory : public AbstractFactory {
public:
	AbstractSmile* createSimle() override{
		return new SheepSimle;
	}

	~SheepFactory() {
		cout << "SheepFactory 被析构了---" << endl;
	}
};

// 定义狮子果实工厂
class LionFactory : public AbstractFactory {
public:
	AbstractSmile* createSimle() override {
		return new LionSimle;
	}

	~LionFactory() {
		cout << "LionFactory 被析构了---" << endl;
	}
};

// 定义蝙蝠果实工厂
class BatFactory : public AbstractFactory {
public:
	AbstractSmile* createSimle() override {
		return new BatSimle;
	}

	~BatFactory() {
		cout << "BatFactory 被析构了---" << endl;
	}
};

int main() {
	AbstractFactory* factory = new LionFactory; // 创建一个狮子工厂
	AbstractSmile* smile = factory->createSimle(); // 利用工厂创建狮子果实
	smile->transform();
	smile->ability();
	delete(smile);
	delete(factory);
	return 0;
}

