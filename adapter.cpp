#include<iostream>
#include<string>
using namespace std;
//适配器模式

// 定义外国人基类
class Foreigner {
public:
	virtual string confession() = 0;
	virtual ~Foreigner(){}

	void setResult(string msg) {  // 设置收到的回复
		cout << "Panda say:" << msg << endl;
	}
};

// 定义美国人和法国人
class American : public Foreigner {
public:
	string confession() override {
		return "美国人忏悔！！！";
	}
};

class French : public Foreigner {
public:
	string confession() override {
		return "法国人忏悔！！！";
	}
};

//定义熊猫类，适配器的父类
class Panda {
public:
	void recvMessage(string msg) {
		cout << msg << endl;
	}
	string sendMessage() {
		return "罪人是不能被饶恕的！！！";
	}
	virtual ~Panda(){}
};

// 定义乔巴基类-适配器（继承熊猫类,即由熊猫指向乔巴的适配器）
class AbstractChopper : public Panda {
public:
	AbstractChopper(Foreigner* f) : m_foreigner(f){}  // 构造函数

	virtual void translateToPanda() = 0;
	virtual void translateToHuman() = 0;
	virtual ~AbstractChopper(){}

protected:
	Foreigner* m_foreigner;
};


// 定义适配器派生类，法国人乔巴和美国人乔巴（由适配器类派生出的指向特定对象的专属适配器）
class AmericanChopper : public AbstractChopper {
public:
	using AbstractChopper::AbstractChopper; // 继承AbstractChopper中所有构造函数

	void translateToPanda() override{
		string	msg = m_foreigner->confession();
		// 翻译并将信息传递给熊猫对象
	recvMessage("美国人说：" + msg);
	}

	void translateToHuman() override {
		string msg = sendMessage();
		// 翻译并将熊猫的话转发给美国人
		m_foreigner->setResult("美国佬：" + msg);
	}
};

class FrenchChopper : public AbstractChopper {
public:
	using AbstractChopper::AbstractChopper; // 继承AbstractChopper中所有构造函数

	void translateToPanda() override {
		string	msg = m_foreigner->confession();
		// 翻译并将信息传递给熊猫对象
		recvMessage("法国人说：" + msg);
	}

	void translateToHuman() override {
		string msg = sendMessage();
		// 翻译并将熊猫的话转发给法国人
		m_foreigner->setResult("法国佬：" + msg);
	}
};

int main() {
	Foreigner* foreigner = new American;
	AbstractChopper* adapt = new AmericanChopper(foreigner);
	adapt->translateToPanda();
	adapt->translateToHuman();
	cout << "=======" << endl;
	foreigner = new French;
	adapt = new FrenchChopper(foreigner);
	adapt->translateToPanda();
	adapt->translateToHuman();
	return 0;
}
