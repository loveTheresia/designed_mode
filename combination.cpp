#include<iostream>
#include<list>
#include<string>
#include<vector>
using namespace std;
//组合模式


// 定义根节点
class AbstractTeam {
public:
	AbstractTeam(string name): m_name(name){}

	string getName(){
		return m_name;
	}

	void setParent(AbstractTeam* team) {
		m_parent = team;
	}

	AbstractTeam* getParent() {
		return m_parent;
	}

	virtual bool hasChild() {  // 不能设置为纯虚函数
		return false; // 默认为无孩子
	}

	virtual void addChild(AbstractTeam* team) {};
	virtual void removeChild(AbstractTeam* team) {};

	virtual void fight() = 0;
	virtual void dispaly() = 0;
	virtual ~AbstractTeam(){}

protected:
	string m_name;
	AbstractTeam* m_parent = nullptr;
};

// 定义叶子节点
class LeafTeam :public AbstractTeam {
public:
	using AbstractTeam::AbstractTeam;
	void fight() override{
		cout << m_parent->getName() + m_name + "与黑胡子的船员进行近距离肉搏战..." << endl;
	}

	void dispaly() override {
		cout << "我是" << m_parent->getName() << "下属的" << m_name << endl;
	}

	~LeafTeam() {
		cout << "我是" << m_parent->getName() << "下属的" << m_name
			<< ", 战斗已经结束, 拜拜..." << endl;
	}
};

// 定义中间节点--管理层
class ManageTeam :public AbstractTeam {
public:
	using AbstractTeam::AbstractTeam;
	bool hasChild() override {
		return true;
	}

	void addChild(AbstractTeam* team) override {
		team->setParent(this); // 设置孩子节点的父节点
		m_children.push_back(team);
	}

	void removeChild(AbstractTeam* team) override {
		team->setParent(nullptr);
		m_children.remove(team);
	}

	void fight() override {
		cout << m_name + "和黑胡子的恶魔果实能力者战斗!!!" << endl;
	}

	void dispaly() override{
		string info = "";
		for (const auto &item : m_children) {
			if (item == m_children.back()) {
				info += item->getName();
			}
			else {
				info += item->getName() + ",";
			}
		}
		cout << m_name  << "的船队：" << info << endl;
	}

	list<AbstractTeam*> getChildren() {
		return m_children;
	}

	~ManageTeam() {
		cout << "我是【" << m_name << "】战斗结束, 拜拜..." << endl;
	}

private:
	list<AbstractTeam*> m_children;
};

// 测试代码
void gameover(AbstractTeam* root) {
	if (root == nullptr)
		return;
	if (root&&root->hasChild()) {
		// dynamic_cast将基类指针转换为继承类指针
		ManageTeam* team = dynamic_cast<ManageTeam*>(root);
		list<AbstractTeam*> children = team->getChildren();
		for (const auto &item : children) {
			gameover(item);
		}
	}
	delete root;
}

void fighting() {
	AbstractTeam* root = new ManageTeam("草帽海贼团");
	vector<string> nameList = {
		"俊美海贼团", "巴托俱乐部", "八宝水军", "艾迪欧海贼团",
		"咚塔塔海贼团", "巨兵海贼团", "约塔玛利亚大船团"
	};
	for (int i = 0; i < nameList.size(); i++) {
		ManageTeam* child = new ManageTeam(nameList.at(i));
		root->addChild(child);
		if (i == nameList.size() - 1) {
			// 给最后一个番队添加子船队
			for (int j = 0; j < 10; j++) {
				LeafTeam* leaf = new LeafTeam("第" + to_string(j + 1) + "番队");
				child->addChild(leaf);
				leaf->fight();
				leaf->dispaly();
			}
			
		}
		child->fight();
		child->dispaly();
	}
	root->fight();
	root->dispaly();

	cout << "===================================================" << endl;
	// 释放资源
	gameover(root);

}

int main() {
	fighting();
	return 0;
}
