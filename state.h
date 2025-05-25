#pragma once
#include<iostream>
#include<string>
using namespace std;

class Sanji;  // 声明状态的所有者类
// 定义状态类--基类
class AbstractState {
public:
	virtual void working(Sanji* sanji) = 0;
	virtual ~AbstractState() {}
};

// 定义状态类的子类
class ForenoonState : public AbstractState {
public:
	void working(Sanji* sanji) override;
};

class AfternoonState : public AbstractState {
public:
	void working(Sanji* sanji) override;
};

class NoonState : public AbstractState {
public:
	void working(Sanji* sanji) override;
};

class EveningState : public AbstractState {
public:
	void working(Sanji* sanji) override;
};

