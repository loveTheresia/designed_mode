#include<iostream>
#include<vector>
#include<list>
#include<algorithm>
//观察者模式


class Observer;

//抽象被观察者类
class Subject
{
public:
    virtual ~Subject() = default;

    //注册观察者
    virtual void attach(Observer* observer) = 0;

    //移除观察者
    virtual void detach(Observer* Observer) = 0;

    //通知
    virtual void notify() = 0;
};

//
class Observer
{
public:
    virtual ~Observer() = default;

    //状态更新接口
    virtual void update() = 0;

};

class Concrete_subject: public Subject
{
private:
    std::list<Observer*> observers;//一组观察者被注册到事件中
    int state; //主题状态

public:
    void setstate(int newstate)
    {
        state = newstate;
        notify();//状态更新时自动通知
    }

    int getstate()const {return state;}

    //实现subject接口
    void attach(Observer* observer)override 
    {
        if(observer && std::find(observers.begin(),observers.end(),observer) != observers.end())
        observers.push_back(observer);
    }

    void detach(Observer* observer)override {observers.remove(observer);}

    void notify() override {for(auto* observer: observers)observer->update();}

};

class Concrete_observerA: public Observer
{
private:
    Concrete_subject* subject;//关联的具体对象

public:
    Concrete_observerA(Concrete_subject* sub): subject(sub){
        subject->attach(this);
    }

    ~Concrete_observerA() noexcept{
        if(subject)subject->detach(this);
    }
    
    void update() override
    {
       std::cout << "Concrete_observerA: Subject state changed to " 
                  << subject->getstate() << std::endl;
    }

};

class Concrete_observerB: public Observer
{
private:
    Concrete_subject* subject;//关联的具体对象

public:
    Concrete_observerB(Concrete_subject* sub): subject(sub){
        subject->attach(this);
    }

    ~Concrete_observerB() noexcept{
        if(subject)subject->detach(this);
    }
    
    void update() override
    {
       std::cout << "Concrete_observerB: Subject state changed to " 
                  << subject->getstate() << std::endl;
    }

};


int main()
{
    Concrete_subject subject;

    Concrete_observerA A(&subject);
    Concrete_observerB B(&subject);

    // 修改主题状态，触发通知
    std::cout << "Setting state to 10..." << std::endl;
    subject.setstate(10);

    std::cout << "\nSetting state to 20..." << std::endl;
    subject.setstate(20);

    // 手动移除观察者A
    A.~Concrete_observerA();

    std::cout << "\nSetting state to 30..." << std::endl;
    subject.setstate(30);

    return 0;
}