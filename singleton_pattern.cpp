#include<iostream>
#include<mutex>
#include<atomic>
#include<queue>
#include<thread>
using namespace std;
//单例模式



//饿汉模式:何时使用单例对象，何时再去创建实例
/*
优点：
	线程安全：C++静态初始化机制，天然线程安全
	实现简单：无需处理多线程同步问题
	性能高：  无锁开销，访问速度快
缺点：
	资源浪费：即使不使用也会产生实例
	初始化顺序问题：依赖其他静态资源时可能引发未定义行为
*/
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
		// 实例在类加载时立即创建
        return instance;
    }
private:
    static singleton_pattern_1* instance;
};
//在程序启动时完成初始化，生命周期与程序一致
singleton_pattern_1* singleton_pattern_1::instance = new singleton_pattern_1();


//懒汉模式
/*
	实例在首次调用getInstance()时创建
	使用双重检查锁保证线程安全
优点：
	延迟加载：按需创建，节省资源
缺点：
	实现复杂：需处理多线程同步和双重检查
	潜在性能损耗：加锁操作引入额外开销
	内存管理风险：需手动释放资源
*/
class singleton_pattern_2
{
	singleton_pattern_2(){}

	singleton_pattern_2(const singleton_pattern_2&) = delete;
	singleton_pattern_2& operator=(const singleton_pattern_2&) = delete;

	static singleton_pattern_2* instance;
	static std::mutex mtx;

public:
	static singleton_pattern_2* getIntance()
	{
		if(instance == nullptr)
		{
			std::lock_guard<std::mutex> lock(mtx);
			if(instance == nullptr)
				instance = new singleton_pattern_2();
		}
		return instance;
	}

	~singleton_pattern_2(){}
};
//类外声明（未初始化），需手动管理内存
//C++静态成员必须类外定义
singleton_pattern_2* singleton_pattern_2::instance = nullptr;
std::mutex singleton_pattern_2::mtx;

//只是一个任务队列
class TaskQueue {
public:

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
	static mutex m_mutex;
	queue<int> m_data; 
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
			cout << "+++ insert data:" << i + 100 << ", thread ID: "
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
	
	t1.join(); 
	t2.join(); 
	return 0;
}


