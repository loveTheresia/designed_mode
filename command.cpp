#include<iostream>
#include<string>
#include<map>
#include<list>
using namespace std;
//命令模式


// 厨师 -- 命令的执行者
class CookerZeff {
public:
	void makeDSX() {
		cout << "做地三鲜-----";
	}

	void makeGBJD() {
		cout << "做宫保鸡丁----";
	}

	void makeYXRS() {
		cout << "做鱼香肉丝-----";
	}

	void makeHSPG() {
		cout << "做红烧排骨-----";
	}
};

// 定义命令类--基类
class AbstractCommand {
public:
	AbstractCommand(CookerZeff* cooker):m_cooker(cooker){}

	virtual void excute() = 0;
	virtual string name() = 0; // 返回菜名
	virtual ~AbstractCommand() {}

protected:
    //命令的基类中指定了执行者
	CookerZeff* m_cooker = nullptr;
};

// 定义子命令--派生类
// 地三鲜
class DSXCommand :public AbstractCommand {
public:
	using AbstractCommand::AbstractCommand;
	void excute() {
		m_cooker->makeDSX();
	}

	string name() {
		return "地三鲜";
	}
};

// 宫保鸡丁
class GBJDCommand :public AbstractCommand {
public:
	using AbstractCommand::AbstractCommand;
	void excute() {
		m_cooker->makeGBJD();
	}

	string name() {
		return "宫保鸡丁";
	}
};

// 鱼香肉丝
class YXRSCommand :public AbstractCommand {
public:
	using AbstractCommand::AbstractCommand;
	void excute() {
		m_cooker->makeYXRS();
	}

	string name() {
		return "鱼香肉丝";
	}
};

// 红烧排骨
class HSPGCommand :public AbstractCommand {
public:
	using AbstractCommand::AbstractCommand;
	void excute() {
		m_cooker->makeHSPG();
	}

	string name() {
		return "红烧排骨";
	}
};

// 定义服务员类--负责发布命令
class WaiterLuffy {
public:
	// 点单
	void setOrder(int index, AbstractCommand* command) {
		cout << index << "号桌点了" << command->name() << endl;
		if (command->name() == "鱼香肉丝") {
			cout << "没有鱼了, 做不了鱼香肉丝, 点个别的菜吧..." << endl;
			return;
		}
		if (m_list.find(index) == m_list.end()) { // 如果该桌没有点过单
			list<AbstractCommand*> list{ command };
			m_list.insert(make_pair(index, list));
		}
		else {
			m_list[index].push_back(command);
		}
	}

	// 撤销订单
	void cancelOrder(int index, AbstractCommand* command) {
		if (m_list.find(index) != m_list.end()) {
			m_list[index].remove(command);
			cout << index << "号顾客取消了" << command->name() << endl;
		}
	}

	// 结账
	void checkOrder(int index) {
		cout << "第[" << index << "]号桌的顾客点的菜是: 【";
		for (const auto &item : m_list[index]) {
			cout << item->name();
			if (item != m_list[index].back()) { // 如果不是最后一个菜
				cout << ",";
			}
		}
		cout << "】" << endl;
	}

	// 下单--发布命令
	void notify(int index) {
		for (const auto &item : m_list[index]) {
			item->excute();
			cout << index << "号桌" << endl;
		}
	}
	
private:
	map<int, list<AbstractCommand*>> m_list; // map<桌号，点菜列表>
};

int main() {
	CookerZeff* zeff = new CookerZeff;
	WaiterLuffy* luffy = new WaiterLuffy;
	AbstractCommand* yxrs = new YXRSCommand(zeff);
	AbstractCommand* gbjd = new GBJDCommand(zeff);
	AbstractCommand* dsx = new DSXCommand(zeff);
	AbstractCommand* hspg = new HSPGCommand(zeff);

	cout << "开始点单！！！！" << endl;
	luffy->setOrder(1, yxrs);
	luffy->setOrder(1, gbjd);
	luffy->setOrder(1, dsx);
	luffy->setOrder(1, hspg);

	luffy->setOrder(2, gbjd);
	luffy->setOrder(2, dsx);
	luffy->setOrder(2, hspg);

	cout << "取消订单=================" << endl;
	luffy->cancelOrder(1, dsx);

	cout << "开始制作--------------------" << endl;
	luffy->notify(1);
	luffy->notify(2);

	cout << "结账+++++++++++++++++++++++++++" << endl;
	luffy->checkOrder(1);
	luffy->checkOrder(2);

	return 0;
}
