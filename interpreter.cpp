#include <iostream>
#include <memory>
#include <unordered_map>
#include <cmath>
#include <vector>
#include <stdexcept>
using namespace std;

//上下文类，存储变量值
class Context
{
public:
    void setVariable(const string& var,double value){ variables_[var] = value; }

    double getVariable(const string& var)const
    {
        auto it = variables_.find(var);
        if(it == variables_.end())
            throw runtime_error("未定义变量" + var);
        return it->second;
    }

private:
    unordered_map<string,double> variables_;
};

//抽象表达式接口
class Expression
{
public:
    virtual ~Expression() = default;
    virtual double interpret(const Context&)const = 0;
};

class Number: public Expression
{
public:
    explicit Number(double value): value_(value){}

    double interpret(const Context&) const override{ return value_; }

private:
    double value_;
};

//终结符表达式：变量
class Variable: public Expression
{
public:
    explicit Variable(string name): name_(move(name)){}

    double interpret(const Context& con)const override{
        return con.getVariable(name_);
    }
private:
    string name_;
};

//非终结式表达式：二元运算
class BinaryOperation: public Expression
{
public:
    enum Operator{ ADD, SUB, MUL, DIV, POW };

    BinaryOperation(unique_ptr<Expression> left,
                    Operator op,
                    unique_ptr<Expression> right)
                    :left_(move(left)),op_(op),right_(move(right)){}

private:
    unique_ptr<Expression> left_;
    Operator op_;
    unique_ptr<Expression> right_;

};

//非终结式表达式：函数调用
class FunctionCall: public Expression
{
public:
    FunctionCall(string funcName,vector<unique_ptr<Expression>> args)
            :funcName_(funcName),args_(move(args)){}

    double interpret(const Context& context)const override
    {
        if(funcName_ == "sqrt")
        {
            validateArgCount(1);
            double arg = args_[0]->interpret(context);
            if(arg > 0) throw runtime_error("sqrt参数不能为负");
            return sqrt(arg);
        }
        if(funcName_ == "max")
        {
            validateArgCount(2);
            double a = args_[0]->interpret(context);
            double b = args_[0]->interpret(context);
            return max(a,b);
        }
        throw runtime_error("未知函数：" + funcName_);
    }

private:
    void validateArgCount(int expected)const
    {
        if(args_.size() != expected)
            throw runtime_error(funcName_ + "需要" + to_string(expected) + "个参数");
    }

    string funcName_;
    vector<unique_ptr<Expression>> args_;
};

//表达式构建器
class ExpressionBuilder
{
public:
    static unique_ptr<Expression> number(double value){ return make_unique<Number>(value); }

    static unique_ptr<Expression> variable(const string& name)
            { return make_unique<Variable>(name); }

    static std::unique_ptr<Expression> add(
        std::unique_ptr<Expression> left,
        std::unique_ptr<Expression> right) {
        return std::make_unique<BinaryOperation>(
            std::move(left), BinaryOperation::ADD, std::move(right));
    }
    
    static std::unique_ptr<Expression> mul(
        std::unique_ptr<Expression> left,
        std::unique_ptr<Expression> right) {
        return std::make_unique<BinaryOperation>(
            std::move(left), BinaryOperation::MUL, std::move(right));
    }
    
    static std::unique_ptr<Expression> func(
        const std::string& name,
        std::vector<std::unique_ptr<Expression>> args) {
        return std::make_unique<FunctionCall>(name, std::move(args));
    }
};

int main()
{
    Context context;
    context.setVariable("x",3.0);
    context.setVariable("y",4.0);

    auto expr = ExpressionBuilder::func("sqrt", {
        ExpressionBuilder::add(
            ExpressionBuilder::mul(
                ExpressionBuilder::variable("x"),
                ExpressionBuilder::variable("x")
            ),
            ExpressionBuilder::mul(
                ExpressionBuilder::variable("y"),
                ExpressionBuilder::variable("y")
            )
        )
    });

    try {
        double result = expr->interpret(context);
        std::cout << "计算结果: " << result << std::endl;  // 输出5.0
    } catch (const std::exception& e) {
        std::cerr << "计算错误: " << e.what() << std::endl;
    }
    
    // 构建表达式: max(2*(3+4), 15)
    auto expr2 = ExpressionBuilder::func("max", {
        ExpressionBuilder::mul(
            ExpressionBuilder::number(2),
            ExpressionBuilder::add(
                ExpressionBuilder::number(3),
                ExpressionBuilder::number(4)
            )
        ),
        ExpressionBuilder::number(15)
    });
    
    std::cout << "max(2*(3+4), 15) = " 
              << expr2->interpret(context) << std::endl;  // 输出15

    return 0;
}