#include<iostream>
#include<string>
using namespace std;
//外观模式


/*
可乐注入系统
能量转换系统，将注入的可乐转换成能量
瞄准系统
目标锁定系统
加农炮控制系统
风来炮稳定系统，抵消后坐力，让船体稳定。
*/

class CokeSystem {
public:
	void immitCoke() {
		cout << "注入可乐！！！" << endl;
	}
};

class EnergySystem {
public:
	void energyCoke() {
		cout << "可乐转换为能量！！！" << endl;
	}
};

class AimLockSystem {
public:
	void aimLock() {
		cout << "瞄准！！！！" << endl;
	}
};

class WindCannon {
public:
	void windCannonFire() {
		cout << "发射风来炮！！！ " << endl;
	}
};

class Cannon {
public:
	void CannonFire() {
		cout << "发生加农炮！！！" << endl;
	}
};

// 外观--用于组合复杂操作
class LionCannon {
public:
	LionCannon(){
		m_coke = new CokeSystem;
		m_energy = new EnergySystem;
		m_aimLock = new AimLockSystem;
		m_cannon = new Cannon;
		m_windCannon = new WindCannon;
	}

	~LionCannon() {
		delete m_coke;
		delete m_energy;
		delete m_aimLock;
		delete m_cannon;
		delete m_windCannon;
	}

	void aimAndLock() {
		m_coke->immitCoke();
		m_energy->energyCoke();
		m_aimLock->aimLock();
	}

	void fire() {
		m_cannon->CannonFire();
		m_windCannon->windCannonFire();
	}

private:
	CokeSystem* m_coke = nullptr;
	EnergySystem* m_energy = nullptr;
	AimLockSystem* m_aimLock = nullptr;
	Cannon* m_cannon = nullptr;
	WindCannon* m_windCannon = nullptr;
};

int main() {
	LionCannon* Sunny = new LionCannon;
	Sunny->aimAndLock();
	cout << "==================" << endl;
	Sunny->fire();
	return 0;
}
