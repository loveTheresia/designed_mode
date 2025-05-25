#include<iostream>
#include<mutex>
#include<atomic>
#include<queue>
#include<thread>
using namespace std;

class singleton_pattern_0
{
public:
    singleton_pattern_0() = delete;
    singleton_pattern_0(const singleton_pattern_0 &s) = delete;
    singleton_pattern_0 & operator = (const singleton_pattern_0 &s) = delete;

    //总结就是将默认构造函数，复制构造函数和赋值全部封掉
    //让这个变量只能用类名调用静态方法或属性
    static singleton_pattern_0* getinstance(){return instance;}
private:
    static singleton_pattern_0* instance;

};

//饿汉模式:何时使用单例对象，何时再去创建实例
class singleton_pattern_1
{
public:
    singleton_pattern_1(){cout<< "Singleton instance created at program start."<<endl;}
     // 私有构造函数，禁止外部实例化
    singleton_pattern_1(const singleton_pattern_1 &s) = delete;//defaule
    singleton_pattern_1 & operator = (const singleton_pattern_1 &s) = delete;//defaule

    static singleton_pattern_1* getinstance()
    {
        if(instance == nullptr)
        instance = new singleton_pattern_1;
        // C++11 后线程安全的局部静态变量
        return instance;
    }
private:
    static singleton_pattern_1* instance;
};

//只是一个任务队列
class TaskQueue {
public:
	// TaskQueue() = delete;
	// TaskQueue(const TaskQueue &t) = delete;
	// TaskQueue & operator = (const TaskQueue &t) = delete;

	static TaskQueue* getinstance() {
		return m_taskQ;
	}

	void print() {
		cout << "我是一个单例对象的一个成员函数" << endl;
	}

	// 判断任务队列是否为空
	bool isEmpty() {
		lock_guard<mutex> locker(m_mutex);// lock_guard管理互斥锁，在方法结束时析构
		bool flag = m_data.empty();
		return flag;
	}
	// 添加任务
	void insertTask(int num) {
		lock_guard<mutex> locker(m_mutex);
		m_data.push(num);
		return;
	}
	// 删除任务
	bool deleteTask() {
		lock_guard<mutex> locker(m_mutex);
		if (m_data.empty())
			return false;
		m_data.pop();
		return true;
	}
	// 取出一个任务（不删除）
	int takeTask() {
		lock_guard<mutex> locker(m_mutex);
		if (m_data.empty())
			return -1;
		int num = m_data.front();
		return num;
	}

private:
	// 在外部不能在直接new一个对象了
	TaskQueue() = default; // 空构造函数
	TaskQueue(const TaskQueue &t) = default; // 拷贝构造函数
	TaskQueue & operator = (const TaskQueue &t) = default; // 赋值构造函数

	// 静态成员变量，存储TaskQueue的唯一实例
	static TaskQueue* m_taskQ;
	static mutex m_mutex;// 用于保护共享资源的互斥锁
	queue<int> m_data; // 定义一个任务队列
};
// 创建一个任务队列实例(初始化，静态成员初始化必须在类的外部)
TaskQueue* TaskQueue::m_taskQ = new TaskQueue;
mutex TaskQueue::m_mutex;

int main() {
	TaskQueue* taskQ = TaskQueue::getinstance();

	// 生产者
	thread t1([=]() {
		for (int i = 0; i < 10; i++) {
			taskQ->insertTask(i + 100);
			// this_thread::get_id() 获取线程id
			cout << "+++ insert data:" << i + 100 << "，thread ID；"
				<< this_thread::get_id() << endl;
			this_thread::sleep_for(chrono::milliseconds(500)); // 休眠500毫秒
		}
	});

	// 消费者
	thread t2([=]() {
		this_thread::sleep_for(chrono::milliseconds(1000));
		while (!taskQ->isEmpty()) {
			int num = taskQ->takeTask();
			cout << "+++ take data:" << num << ", thread ID:" <<
				this_thread::get_id() << endl;
			taskQ->deleteTask();
			this_thread::sleep_for(chrono::milliseconds(1000));
		}
	});
	
	t1.join(); // t1阻塞主进程
	t2.join(); // t2阻塞主进程
	return 0;
}


