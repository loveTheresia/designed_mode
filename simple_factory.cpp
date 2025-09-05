#include<iostream>
using namespace std;
//简单工厂模式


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

// 定义工厂（简单工厂模式，只有一个工厂）
enum class Type:char{Sheep, Lion, Bat}; // 设置枚举类型Type，底层存储为char
class SmileFactory {
public:
	AbstractSmile* createSimle(Type type) {
		AbstractSmile* ptr = nullptr; // 基类指针可以指向派生类对象
		switch (type) {
			case Type::Sheep:
				ptr = new SheepSimle;
				break;
			case Type::Lion:
				ptr = new LionSimle;
				break;
			case Type::Bat:
				ptr = new BatSimle;
				break;
			default:
				break;
		}
		return ptr;
	}
};

int main() {
	SmileFactory* factory = new SmileFactory;
	AbstractSmile* smile = factory->createSimle(Type::Lion);
	smile->transform();
	smile->ability();
	return 0;
}
