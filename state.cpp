#include"state.h"
#include"Sanji.h"
#include<vector>
//状态模式


void ForenoonState::working(Sanji* sanji){
	int time = sanji->getClock();
	if (time < 8) {
		cout << "当前时间<" << time << ">点, 准备早餐, 布鲁克得多喝点牛奶..." << endl;
	}
	else if (time < 11) {
		cout << "当前时间<" << time << ">点, 去船头钓鱼, 储备食材..." << endl;
	}
	else {
		sanji->setState(new NoonState);
		sanji->working();
	}
}

void NoonState::working(Sanji* sanji) {
	int time = sanji->getClock();
	if (time < 13){
		cout << "当前时间<" << time << ">点, 去厨房做午饭, 给路飞多做点肉..." << endl;
	}
	else{
		sanji->setState(new AfternoonState);  // 将状态切换到下午
		sanji->working();
	}
}

void AfternoonState::working(Sanji* sanji) {
	int time = sanji->getClock();
	if (time < 15){
		cout << "当前时间<" << time << ">点, 准备下午茶, 给罗宾和娜美制作爱心甜点..." << endl;
	}
	else if (time > 15 && time < 18){
		cout << "当前时间<" << time << ">点, 和乔巴去船尾钓鱼, 储备食材..." << endl;
	}
	else{
		sanji->setState(new EveningState);  // 状态切换到晚上
		sanji->working();
	}
}

void EveningState::working(Sanji* sanji) {
	int time = sanji->getClock();
	if (time < 19){
		cout << "当前时间<" << time << ">点, 去厨房做晚饭, 让索隆多喝点汤..." << endl;
	}
	else{
		cout << "当前时间<" << time << ">点, 今天过得很高兴, 累了睡觉了..." << endl;
	}
}

int main() {
	Sanji* sanji = new Sanji;
	// 时间点
	vector<int> data{ 7, 10, 12, 14, 16, 18, 22 };
	for (int i = 0; i < data.size(); i++) {
		sanji->setClock(data.at(i));  // 设置当前时间
		sanji->working();  // 当前时间工作(根据时间进行状态切换)
	}

	delete sanji;
	return 0;
}
