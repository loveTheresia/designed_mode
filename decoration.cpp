#include <iostream>  // 包含输入输出流库
#include <memory>    // 包含智能指针库
#include <string>    // 包含字符串处理库

// ===== 抽象组件 =====
// 定义所有饮料的公共接口
class Beverage {
public:
    virtual ~Beverage() = default;  // 虚析构确保多态删除，避免内存泄漏
    virtual std::string getDescription() const = 0;  // 纯虚函数：获取饮料描述，子类必须实现
    virtual double cost() const = 0;                // 纯虚函数：计算饮料价格，子类必须实现
};

// ===== 具体组件 =====
// 浓缩咖啡（基础对象），继承自Beverage
class Espresso : public Beverage {
public:
    // 重写getDescription函数
    std::string getDescription() const override {
        return "Espresso";  // 返回浓缩咖啡的描述
    }
    // 重写cost函数
    double cost() const override {
        return 1.99;  // 返回浓缩咖啡的基础价格
    }
};

// ===== 抽象装饰器 =====
// 所有饮料装饰器的基类，继承自Beverage
class BeverageDecorator : public Beverage {
protected:
    std::shared_ptr<Beverage> beverage;  // 组合持有被装饰对象的智能指针
public:
    // 构造函数，接受一个Beverage的共享指针
    BeverageDecorator(std::shared_ptr<Beverage> b) : beverage(std::move(b)) {}
};

// ===== 具体装饰器 =====
// 牛奶装饰器，继承自BeverageDecorator
class MilkDecorator : public BeverageDecorator {
public:
    // 构造函数，接受一个Beverage的共享指针并调用基类构造函数
    MilkDecorator(std::shared_ptr<Beverage> b) : BeverageDecorator(std::move(b)) {}
    
    // 重写getDescription函数
    std::string getDescription() const override {
        return beverage->getDescription() + ", Milk";  // 在原有描述后加入牛奶
    }
    
    // 重写cost函数
    double cost() const override {
        return beverage->cost() + 0.5;  // 在原有价格基础上增加牛奶费用
    }
};

// 糖装饰器，继承自BeverageDecorator
class SugarDecorator : public BeverageDecorator {
public:
    // 构造函数，接受一个Beverage的共享指针并调用基类构造函数
    SugarDecorator(std::shared_ptr<Beverage> b) : BeverageDecorator(std::move(b)) {}
    
    // 重写getDescription函数
    std::string getDescription() const override {
        return beverage->getDescription() + ", Sugar";  // 在原有描述后加入糖
    }
    
    // 重写cost函数
    double cost() const override {
        return beverage->cost() + 0.2;  // 在原有价格基础上增加糖的费用
    }
};

// 奶油装饰器，继承自BeverageDecorator
class WhipDecorator : public BeverageDecorator {
public:
    // 构造函数，接受一个Beverage的共享指针并调用基类构造函数
    WhipDecorator(std::shared_ptr<Beverage> b) : BeverageDecorator(std::move(b)) {}
    
    // 重写getDescription函数
    std::string getDescription() const override {
        return beverage->getDescription() + ", Whip";  // 在原有描述后加入奶油
    }
    
    // 重写cost函数
    double cost() const override {
        return beverage->cost() + 0.7;  // 在原有价格基础上增加奶油费用
    }
};


int main() {
    // 步骤1：创建基础对象（无装饰）
    std::shared_ptr<Beverage> coffee = std::make_shared<Espresso>();  // 创建浓缩咖啡的共享指针
    std::cout << "基础饮料: " << coffee->getDescription()  // 输出基础饮料的描述
              << "\t价格: $" << coffee->cost() << std::endl;  // 输出基础饮料的价格

    // 步骤2：动态叠加装饰（牛奶 → 糖 → 奶油）
    coffee = std::make_shared<MilkDecorator>(coffee);  // 将牛奶装饰器应用于coffee
    coffee = std::make_shared<SugarDecorator>(coffee);  // 将糖装饰器应用于coffee
    coffee = std::make_shared<WhipDecorator>(coffee);   // 将奶油装饰器应用于coffee
    //share_ptr智能指针会形成指针链，看似只有一个对象coffee，实际指向了多个对象（基类+装饰器）
    /*
        就像这样
        WhipDecorator
        └── (shared_ptr) → SugarDecorator
            └── (shared_ptr) → MilkDecorator
                └── (shared_ptr) → Espresso
    */

    std::cout << "装饰后饮料: " << coffee->getDescription() 
              << "\t价格: $" << coffee->cost() << std::endl; 

    return 0;  
}