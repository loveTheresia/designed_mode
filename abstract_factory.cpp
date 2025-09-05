#include<iostream>
#include<string>
using namespace std;
//抽象工厂模式


// 定义船体基类
class ShipBody {
public:
	virtual string getBody() = 0;
	virtual ~ShipBody() {}
};

// 创建船体的派生类
// 木头船体
class WoodBody : public ShipBody {
public:
	string getBody() override {
		return "使用<木材>制作船体....";
	}
};

// 钢铁船体
class IronBody : public ShipBody {
public:
	string getBody() override {
		return "使用<钢铁>制作船体....";
	}
};

// 合成金属船体
class MetalBody : public ShipBody {
public:
	string getBody() override {
		return "使用<合成金属>制作船体....";
	}
};

// 定义引擎基类
class Engine {
public:
	virtual string getEngine() = 0;
	virtual ~Engine(){}
};

// 定义引擎的派生类
// 手动引擎
class Human : public Engine {
public:
	string getEngine() override {
		return "船的动力方式是<手动>";
	}
};

// 内燃机引擎
class Diesel : public Engine {
public:
	string getEngine() override {
		return "船的动力方式是<内燃机>";
	}
};

// 核反应堆引擎
class Nuclear : public Engine {
public:
	string getEngine() override {
		return "船的动力方式是<核反应堆>";
	}
};

// 定义武器基类
class Weapon {
public:
	virtual string getWeapon() = 0;
	virtual ~Weapon(){}
};

// 定义武器派生类
// 枪
class Gun : public Weapon {
public:
	string getWeapon() override {
		return "船上的武器系统是<枪>";
	}
};

// 炮
class Cannon : public Weapon {
public:
	string getWeapon() override {
		return "船上的武器系统是<炮>";
	}
};

// 激光
class Laser : public Weapon {
public:
	string getWeapon() override {
		return "船上的武器系统是<激光>";
	}
};

// 定义船的类，由船体，武器，引擎组成
class Ship {
public:
	Ship(ShipBody* body, Engine* engine, Weapon* weapon ) : 
		m_body(body), m_engine(engine), m_weapon(weapon){}

	~Ship() { // 析构函数
		delete m_body;
		delete m_engine;
		delete m_weapon;
	}

	string getProperty() { // 获取属性
		string info = m_body->getBody() + m_engine->getEngine() + m_weapon->getWeapon();
		return info;
	}

private:
	ShipBody*  m_body;
	Engine* m_engine;
	Weapon* m_weapon;
};

// 定义抽象工厂
class AbstractFactory {
public:
	virtual Ship* createShip() = 0;
	virtual ~AbstractFactory() {}
};

// 定义具体生成的船工厂
// 基础型
class BasicFactory : public AbstractFactory {
public:
	Ship* createShip() {
		Ship* ship = new Ship(new WoodBody, new Human, new Gun);
		cout << "<基础型>船已制造完毕！！！！" << endl;
		return ship;
	}
};

// 标准型
class StandardFactory : public AbstractFactory {
public:
	Ship* createShip() {
		Ship* ship = new Ship(new IronBody, new Diesel, new Cannon);
		cout << "<标准型>船已制造完毕！！！！" << endl;
		return ship;
	}
};

// 旗舰型
class AltimateFactory : public AbstractFactory {
public:
	Ship* createShip() {
		Ship* ship = new Ship(new MetalBody, new Nuclear, new Laser);
		cout << "<旗舰型>船已制造完毕！！！！" << endl;;
		return ship;
	}
};

int main() {
	AbstractFactory* factory = new AltimateFactory; // 建造一个旗舰型船厂
	Ship* ship = factory->createShip();
	cout << ship->getProperty() << endl;
	delete ship;
	delete factory;
	return 0;
}

