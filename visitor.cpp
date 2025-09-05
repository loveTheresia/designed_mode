#include <iostream>
#include <vector>
#include <memory>
//访问者模式


// 前向声明具体元素类
class Circle;
class Rectangle;
const double M_PI = 3.14;

// 抽象访问者接口
class Visitor {
public:
    virtual void visit(Circle* circle) = 0;
    virtual void visit(Rectangle* rect) = 0;
    virtual ~Visitor() = default;
};

// 抽象元素接口
class Shape {
public:
    virtual void accept(Visitor& visitor) = 0;
    virtual ~Shape() = default;
};

// 具体元素：圆形
class Circle : public Shape {
private:
    double radius;
public:
    explicit Circle(double r) : radius(r) {}
    
    double getRadius() const { return radius; }
    
    void accept(Visitor& visitor) override {
        visitor.visit(this);  // 双重分派关键步骤
    }
};

// 具体元素：矩形
class Rectangle : public Shape {
private:
    double width, height;
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    
    void accept(Visitor& visitor) override {
        visitor.visit(this);  // 双重分派关键步骤
    }
};

// 具体访问者：面积计算器
class AreaVisitor : public Visitor {
public:
    void visit(Circle* circle) override {
        std::cout << "Circle Area: " << M_PI * circle->getRadius() * circle->getRadius() << std::endl;
    }
    
    void visit(Rectangle* rect) override {
        std::cout << "Rectangle Area: " << rect->getWidth() * rect->getHeight() << std::endl;
    }
};

// 具体访问者：周长计算器
class PerimeterVisitor : public Visitor {
public:
    void visit(Circle* circle) override {
        std::cout << "Circle Perimeter: " << 2 * M_PI * circle->getRadius() << std::endl;
    }
    
    void visit(Rectangle* rect) override {
        std::cout << "Rectangle Perimeter: " << 2 * (rect->getWidth() + rect->getHeight()) << std::endl;
    }
};

// 对象结构类（可选）
class ShapeCollection {
private:
    std::vector<std::shared_ptr<Shape>> shapes;
public:
    void addShape(std::shared_ptr<Shape> shape) {
        shapes.push_back(shape);
    }
    
    void accept(Visitor& visitor) {
        for (const auto& shape : shapes) {
            shape->accept(visitor);
        }
    }
};

int main() {
    // 创建对象结构
    ShapeCollection collection;
    collection.addShape(std::make_shared<Circle>(5.0));
    collection.addShape(std::make_shared<Rectangle>(4.0, 6.0));
    
    // 创建访问者
    AreaVisitor areaVisitor;
    PerimeterVisitor perimeterVisitor;
    
    // 执行操作
    std::cout << "=== Calculating Areas ===" << std::endl;
    collection.accept(areaVisitor);
    
    std::cout << "\n=== Calculating Perimeters ===" << std::endl;
    collection.accept(perimeterVisitor);
    
    return 0;
}