#include<iostream>
#include<vector>
#include<map>
#include<string>
using namespace std;
//生成器模式


/*
1. 定义船相关类
2. 定义生成器类--用于创造相关零件
3. 管理者类-> 建造不同规格的船,管理建造者类
4. 编写测试代码
*/

// 定义桑尼号的船
// 存储已经建造好的零部件
class SunnyShip {
public:
	void addParts(string name) {
		m_parts.push_back(name);
	}

	void showParts() {
		for (const auto &item : m_parts)
			cout << item << " ";
		cout << endl;
	}

private:
	vector<string> m_parts; // 保存零部件
};

// 定义梅丽号船
class MerryShip {
public:
	void assemble(string name, string part) {
		m_parts.insert(make_pair(name, part));
	}

	void showParts() {
		for (const auto &item : m_parts)
			cout << item.first << ":" << item.second << " ";
		cout << endl;
	}

private:
	map<string, string> m_parts; // 表示<零件,使用位置>的键值对
};

// 定义生成器类
// 定义基类
class Builder {
public:
	virtual void reset() = 0; // 用于重置内存
	virtual void buildBody() = 0; 
	virtual void buildWeapon() = 0;
	virtual void buildEngine() = 0;
	virtual void buildInterior() = 0;
	virtual ~Builder() {}
};

// 定义桑尼号生成器
class SunnyBuilder : public Builder {
public:
	SunnyBuilder() {
		reset();
	}

	void reset() {
		m_sunny = new SunnyShip;
	}

	SunnyShip* getSunnyShip() {
		SunnyShip* ship = m_sunny;
		m_sunny = nullptr; // m_sunny不再维护此内存
		return ship;
	}

	void buildBody() override {
		m_sunny->addParts("船体是神树亚当");
	}

	void buildWeapon() override {
		m_sunny->addParts("武器是狮吼炮");
	}

	void buildEngine() override {
		m_sunny->addParts("可乐驱动的内燃机");
	}

	void buildInterior() override {
		m_sunny->addParts("非常豪华的内饰装修");
	}

	~SunnyBuilder() { // 析构
		if (m_sunny)
			delete(m_sunny);
	}

private:
	SunnyShip* m_sunny;
};

// 定义梅尼号生成器
class MerryBuilder : public Builder {
public:
	MerryBuilder() {
		reset();
	}

	void reset() {
		m_merry = new MerryShip;
	}

	MerryShip* getMerryShip() {
		MerryShip* ship = m_merry;
		m_merry = nullptr; // m_sunny不再维护此内存
		return ship;
	}

	void buildBody() override {
		m_merry->assemble("船体是优质木材", "船体");
	}

	void buildWeapon() override {
		m_merry->assemble("武器是四门大炮", "武器");
	}

	void buildEngine() override {
		m_merry->assemble("蒸汽机", "引擎");
	}

	void buildInterior() override {
		m_merry->assemble("非常豪华的内饰装修", "内饰");
	}

	~MerryBuilder() { // 析构
		if (m_merry)
			delete(m_merry);
	}

private:
	MerryShip* m_merry;
};

// 创建管理者类，建造不同种类的船
class Dirctor {
public:
	void setBuilder(Builder* builder) {
		m_builder = builder;
	}

	// 创建不同规格的船
	// 简约型（船体+ 引擎）
	void buildSimpleShip() {
		m_builder->buildBody();
		m_builder->buildEngine();
	}

	// 标准型（船体+引擎+武器）
	void buildStandardShip() {
		buildSimpleShip();
		m_builder->buildWeapon();
	}

	// 豪华型（船体+ 引擎+武器+内饰）
	void buildRegalShip() {
		buildStandardShip();
		m_builder->buildInterior();
	}

private:
	Builder* m_builder = nullptr;
};

// 测试代码
// 建造桑尼号
void buildSunnyShip() {
	Dirctor* dirctor = new Dirctor;
	SunnyBuilder* builder = new SunnyBuilder;
	dirctor->setBuilder(builder);

	// 建造简约型
	dirctor->buildSimpleShip(); // 将船的对象保存在builder中
	SunnyShip* ship = builder->getSunnyShip(); // 得到桑尼号对象
	ship->showParts(); // 打印零件
	delete(ship); // 释放简约型的桑尼号

	// 建造标准型
	builder->reset(); // 重新开辟一个空间，存放桑尼号对象
	dirctor->buildStandardShip();
	ship = builder->getSunnyShip();
	ship->showParts();
	delete(ship); // 释放标准型

	// 建造豪华型
	builder->reset(); // 重新开辟一个空间，存放桑尼号对象
	dirctor->buildRegalShip();
	ship = builder->getSunnyShip();
	ship->showParts();
	delete(ship); // 释放豪华型
	delete(builder);
	delete(dirctor);
}

// 建造梅尼号
void buildMerryShip() {
	Dirctor* dirctor = new Dirctor;
	MerryBuilder* builder = new MerryBuilder;
	dirctor->setBuilder(builder);

	// 建造简约型
	dirctor->buildSimpleShip(); // 将船的对象保存在builder中
	MerryShip* ship = builder->getMerryShip(); // 得到梅尼号对象
	ship->showParts(); // 打印零件
	delete(ship); // 释放简约型的梅尼号

	// 建造标准型
	builder->reset(); // 重新开辟一个空间，存放梅尼号对象
	dirctor->buildStandardShip();
	ship = builder->getMerryShip();
	ship->showParts();
	delete(ship); // 释放标准型

	// 建造豪华型
	builder->reset(); // 重新开辟一个空间，存放梅尼号对象
	dirctor->buildRegalShip();
	ship = builder->getMerryShip();
	ship->showParts();
	delete(ship); // 释放豪华型
	delete(builder);
	delete(dirctor);
}

int main() {
	buildSunnyShip();
	cout << "======================" << endl;
	buildMerryShip();
	return 0;
}
