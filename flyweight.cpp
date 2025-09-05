#include<iostream>
#include<string>
#include<map>
#include<vector>
using namespace std;
//享元模式

// 创建享元对象基类
class FlyWeightBody {
public:
	FlyWeightBody(string sprite):m_sprite(sprite){}

	virtual void move(int x, int y, int speed) = 0;
	virtual void draw(int x, int y) = 0; // 重绘
	~FlyWeightBody(){}

protected:
	string m_sprite; // 精灵图
	string m_color;
};

// 创建享元类派生类
// 炮弹类
class SharedBombBody :public FlyWeightBody {
public:
	using FlyWeightBody::FlyWeightBody;
	void move(int x, int y, int speed) override {
		cout << "炸弹在（" << x << "," << y << ")处以" << speed << "的速度移动" << endl;
	}

	void draw(int x, int y) override {
		cout << "在(" << x << "," << y << ")处重绘炸弹！！！！" << endl;
	}
};

// 彩弹类
class UniqueBombBody :public FlyWeightBody {
public:
	using FlyWeightBody::FlyWeightBody;
	void move(int x, int y, int speed) override {
		cout << "彩弹在（" << x << "," << y << ")处以" << speed << "的速度移动" << endl;
	}

	void draw(int x, int y) override {
		cout << "在(" << x << "," << y << ")处重绘彩弹！！！！" << endl;
	}
};

// 炸弹类完全体（包含动态资源和静态资源）
class LaunchBomb {
public:
	LaunchBomb(FlyWeightBody* body):m_body(body){}

	int getX() {
		return m_x;
	}

	int getY() {
		return m_y;
	}

	int getSpeed() {
		return m_speed;
	}

	void setSpeed(int speed) {
		m_speed = speed;
	}

	void move(int x, int y) {
		m_x = x;
		m_y = y;
		m_body->move(m_x, m_y, m_speed);
		draw();
	}

	void draw() {
		m_body->draw(m_x, m_y);
	}

private:
	int m_x = 0;
	int m_y = 0;
	int m_speed = 100;
	FlyWeightBody* m_body = nullptr;
};

// 设置管理享元对象(炮弹类)的工厂类
class BombBodyFactory {
public:
	FlyWeightBody* getSharedBody(string name) {
		FlyWeightBody* data = nullptr;
		for (const auto &item : m_sharedMap) {
			if (item.first == name) {
				data = item.second;
				cout << "正在复用：" << name << endl;
				break;
			}
		}
		if (data == nullptr) {
			data = new SharedBombBody(name);
			cout << "正在创建：" << name << endl;
			m_sharedMap.insert(make_pair(name, data));
		}
		return data;
	}

	~BombBodyFactory() {
		for (const auto &item : m_sharedMap) {
			delete item.second;
		}
	}

private:
	map<string, FlyWeightBody*> m_sharedMap;
};


int main() {
	// 炮弹实例
	BombBodyFactory* factory = new BombBodyFactory;
	vector<LaunchBomb*> launchlist;
	vector<string> namelist = { "撒旦-1", "撒旦-1", "撒旦-2", "撒旦-2", "撒旦-2", "撒旦-3" };
	for (auto name : namelist) {
		int x = 0, y = 0;
		LaunchBomb* bomb = new LaunchBomb(factory->getSharedBody(name));
		for (int i = 0; i < 3; i++) {
			x += rand() % 100;
			y += rand() % 50;
			bomb->move(x, y);
		}
		cout << "=================================" << endl;
		launchlist.push_back(bomb);
	}
	cout << "----------------------------------" << endl;
	// 彩弹实例
	UniqueBombBody* unique = new UniqueBombBody("大彩弹");
	LaunchBomb* colorBomb = new LaunchBomb(unique);
	for (int i = 0; i < 3; i++) {
		int x = 0, y = 0;
		x += rand() % 100;
		y += rand() % 50;
		colorBomb->move(x, y);
	}

	// 释放内存
	for (auto item : launchlist) {
		delete item;
	}
	delete factory;
	delete unique;
	delete colorBomb;

	return 0;
}
