#include<iostream>
#include<string>
using namespace std;
//代理模式

// 创建服务接口的类（代理必须遵循该接口才能伪装服务对象）
class Communication {
public:
	virtual void communicate() = 0;
	virtual ~Communication() {}
};


// 创建服务类(具体实现接口的方法)
class Speaker :public Communication {
public:
	void communicate() override {
		cout << "通讯交流！！！" << endl;
	}
};

// 创建代理类
class DenDenMushi :public Communication {
public:
	DenDenMushi(){
		m_isStart = true;
		m_speaker = new Speaker;
	}

	bool isStart() {
		return m_isStart;
	}

	void setStart(bool flag) {
		m_isStart = flag;
	}

	void communicate() override {
		if (m_speaker) {
			cout << "电话虫代理模仿！！！！" << endl;
			m_speaker->communicate();
		}
	}

	~DenDenMushi() {
		if (m_speaker) {
			delete m_speaker;
		}
	}

private:
	bool m_isStart = false;
	Speaker* m_speaker = nullptr;  // 被代理的对象
};

int main() {
	// 直接交流
	Communication* speaker = new Speaker;
	speaker->communicate();
	cout << "=========================" << endl;
	delete speaker;

	// 通过电话虫交流
	speaker = new DenDenMushi;
	speaker->communicate();
	delete speaker;

	return 0;
}
