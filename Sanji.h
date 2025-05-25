#pragma once
#include<iostream>
#include"state.h"
using namespace std;

// 定义状态的所有者类
class Sanji {
public:
	Sanji() {
		m_state = new ForenoonState;  // 默认创建一个上午的状态
	}

	~Sanji() {
		if (m_state != nullptr) {
			delete m_state;
		}
	}

	void working() {
		m_state->working(this);
	}

	int getClock() {
		return m_clock;
	}

	void setClock(int time) {
		m_clock = time;
	}

	void setState(AbstractState* state) {
		if (m_state != nullptr) {
			delete m_state;
		}
		m_state = state;
	}

private:
	int m_clock = 0;
	AbstractState* m_state = nullptr;
};
