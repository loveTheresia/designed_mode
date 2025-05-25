#include <iostream>
#include <memory>

// 前向声明
class Context;

// 抽象状态类（State）
class State {
public:
    virtual ~State() = default;
    virtual void handleRequest() = 0;
    virtual void setContext(std::shared_ptr<Context> context) = 0;  // 新增纯虚函数
};

// 具体状态类A（ConcreteStateA）
class ConcreteStateA : public State {
public:
    void handleRequest() override {
        std::cout << "State A: Handling request\n";
        // 状态转换逻辑
        context_->setState(std::make_shared<ConcreteStateB>());
    }

    void setContext(std::shared_ptr<Context> context) override {
        context_ = context;
    }

private:
    std::shared_ptr<Context> context_;
};

// 具体状态类B（ConcreteStateB）
class ConcreteStateB : public State {
public:
    void handleRequest() override {
        std::cout << "State B: Handling request\n";
        context_->setState(std::make_shared<ConcreteStateA>());
    }

    void setContext(std::shared_ptr<Context> context) override {
        context_ = context;
    }

private:
    std::shared_ptr<Context> context_;
};

// 上下文类（Context）
class Context: public std::enable_shared_from_this<Context> {
public:
    Context(std::shared_ptr<State> state) {
        setState(state);
    }

    void setState(std::shared_ptr<State> newState) {
        if (currentState_) {
            currentState_.reset();  // 释放旧状态
        }
        currentState_ = newState;
        if (currentState_) {
            currentState_->setContext(shared_from_this());  // 建立关联
        }
    }

    void request() {
        if (currentState_) {
            currentState_->handleRequest();
        }
    }

private:
    std::shared_ptr<State> currentState_;
};

// 演示代码
int main() {
    auto context = std::make_shared<Context>(std::make_shared<ConcreteStateA>());

    std::cout << "Initial state:\n";
    context->request();

    std::cout << "\nAfter first transition:\n";
    context->request();

    std::cout << "\nAfter second transition:\n";
    context->request();

    return 0;
}