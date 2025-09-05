#include<iostream>
#include<string>
#include<map>
#include<vector>
using namespace std;
//备忘录模式


// 数据类
//创建备忘录--原发器状态快照的值对象
class History {
public:
	History(string msg):m_msg(msg){}

	string getHistory() {
		return m_msg;
	}

private:
	string m_msg;
};

// 事件的亲历者
// 创建原发器--负责生成自身状态的快照， 也可以在需要时通过快照恢复自身状态
class JiaoPenJi {
public:
	void setState(string msg) {  // 设置快照
		m_msg = msg;
	}

	string getState() {  // 获取状态
		return m_msg;
	}

	History* saveHistory() {
		return new History(m_msg);
	}

	// 得到历史信息--不负责加载具体信息，具体信息由记录者加载
	void getStateFromHistory(History* history) {
		m_msg = history->getHistory();
	}

	void beiDaddyDa() {
		cout << "脚盆鸡被兔子狠狠地揍了又揍, 终于承认了它们之前不承认的这些罪行: " << endl;
	}

private:
	string m_msg;
};

// 事件的记录者
// 创建负责人类---仅知道 “何时” 和 “为何” 捕捉原发器的状态， 以及何时恢复状态。
class Recorder {
public:
	void addHistory(int index, History* history) { // 记录数据
		m_history.insert(make_pair(index, history));
	}

	History* getHistory(int index) {
		if (m_history.find(index) != m_history.end()) {
			return m_history[index];
		}
		return nullptr;
	}

private:
	map<int, History*> m_history;
};

int main() {
	vector<string> msg{
		"1",
		"2",
		"3",
		"4",
		"5",
		"6",
		"7",
		"8"
	};

	// 记录历史
	JiaoPenJi* jiaopenji = new JiaoPenJi;
	Recorder* recorder = new Recorder;
	for (int i = 0; i < msg.size(); i++) {
		// 具体历史保存实现
		jiaopenji->setState(msg.at(i));
		History* history = jiaopenji->saveHistory();
		recorder->addHistory(i, history);
		
	}

	jiaopenji->beiDaddyDa();
	// 载入历史
	for (int i = 0; i < msg.size(); i++) {
		History* history = recorder->getHistory(i);
		// 重载历史的具体实现
		jiaopenji->getStateFromHistory(history);
		cout << "--- " << jiaopenji->getState() << " ---- " << endl;;
	}

	delete jiaopenji;
	delete recorder;
	return 0;

}
