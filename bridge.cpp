#include<iostream>
#include<string>
#include<map>
using namespace std;
//桥接模式

// 定义实现部分---人
struct Person{
	// 构造函数
	Person(string name, string job, string ability, string reward, string beizhu) {
		this->name = name;
		this->job = job;
		this->ability = ability;
		this->reward = reward;
		this->beizhu = beizhu;
	}

	~Person() {
		cout << name << "被析构了" << endl;
	}

	string name;
	string job;
	string ability;
	string reward;
	string beizhu;
};

class AbstractTeam {
public:
	AbstractTeam(string name): m_name(name){}

	void addMember(Person* p) {
		m_member.insert(make_pair(p->name, p));
	}

	void show() {
		cout << m_name << ":" << endl;
		for (const auto &item : m_member) {
			cout << "【name:" << item.second->name
				<< ", job:" << item.second->job
				<< ", ability:" << item.second->ability
				<< ", reward:" << item.second->reward
				<< ", beizhu:" << item.second->beizhu
				<< "】" << endl;
		}
	}

	virtual ~AbstractTeam() {  // 析构添加的成员
		for (const auto &item : m_member) {
			delete item.second;
		}
	}

	virtual void excuteTask() = 0;

protected:
	string m_name;
	map<string, Person*> m_member; // 保存<成员名，成员指针>的键值对
};

// 草帽团队
class CaomaoTeam :public AbstractTeam {
public:
	using AbstractTeam::AbstractTeam;

	void excuteTask() override {
		cout << "在海上冒险,找到ONE PIECE, 成为海贼王" << endl;
	}
};


// 海军
class SmokerTeam :public AbstractTeam {
public:
	using AbstractTeam::AbstractTeam;

	void excuteTask() override {
		cout << "为了正义，将草帽海贼团一网打尽" << endl;
	}
};

// 定义抽象部分--船（船聚合人后，变成不同的船）
class AbstractShip {
public:
	AbstractShip(AbstractTeam* team):m_team(team){}

	void show() {
		m_team->show();
		m_team->excuteTask();
	}

	virtual string getName() = 0;
	virtual void feature() = 0;
	virtual ~AbstractShip(){}

protected:
	AbstractTeam* m_team;
};

// 梅利号
class Merry : public AbstractShip {
public:
	using AbstractShip::AbstractShip;
	string getName() override {
		return "前进·梅利号";
	}

	void feature() override {
		cout << getName() << " -- 船首为羊头, 在司法岛化身船精灵舍己救下了草帽一伙！" << endl;
	}
};

// 海军号
class HaiJunShip : public AbstractShip
{
public:
	using AbstractShip::AbstractShip;
	string getName() override
	{
		return string("无敌海军号");
	}
	void feature() override
	{
		cout << getName() << " -- 船底由海楼石建造, 可以穿过无风带的巨大炮舰!" << endl;
	}
};

int main() {
	// 草帽海贼团
	AbstractTeam* team = new CaomaoTeam("草帽海贼团");
	Person* luffy = new Person("路飞", "船长", "橡胶果实能力者", "30亿贝里", "爱吃肉");
	Person* zoro = new Person("索隆", "剑士", "三刀流", "11亿1100万贝里", "路痴");
	Person* sanji = new Person("山治", "厨师", "隐形黑", "10亿3200万贝里", "好色");
	Person* nami = new Person("娜美", "航海士", "天候棒+宙斯", "3亿6600万贝里", "喜欢钱");
	team->addMember(luffy);
	team->addMember(zoro);
	team->addMember(sanji);
	team->addMember(nami);
	AbstractShip* ship = new Merry(team);
	ship->feature();
	ship->show();
	delete ship;
	delete team;

	cout << "=====================================" << endl;

	// 斯摩格的船队
	team = new SmokerTeam("斯摩格的海军部队");
	Person* smoker = new Person("斯摩格", "中将", "冒烟果实能力者", "", "爱吃烟熏鸡肉");
	Person* dasiqi = new Person("达斯琪", "大佐", "一刀流", "", "近视");
	team->addMember(smoker);
	team->addMember(dasiqi);
	ship = new HaiJunShip(team);
	ship->feature();
	ship->show();

	delete team;
	delete ship;


}

