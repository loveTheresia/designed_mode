#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;
//中介者模式


// 抽象中介者
class Mediator {
public:
    virtual void registerRenter(std::shared_ptr<class Colleague>) = 0;
    virtual void registerLandlord(std::shared_ptr<class Colleague>) = 0;
    virtual void sendRenterMessage(const std::string& message, std::shared_ptr<class Colleague> sender) = 0;
    virtual void sendLandlordMessage(const std::string& message, std::shared_ptr<class Colleague> sender) = 0;
    virtual ~Mediator() = default;
};

// 抽象同事类
class Colleague {
protected:
    Mediator* mediator_;
public:
    Colleague(Mediator* mediator) : mediator_(mediator) {}
    virtual void sendMessage(const std::string& message) = 0;
    virtual void receiveMessage(const std::string& message) = 0;
    virtual ~Colleague() = default;
};

// 具体中介者：房屋中介
class HouseMediator : public Mediator {
private:
    std::shared_ptr<Colleague> renter_;
    std::shared_ptr<Colleague> landlord_;
public:
    void registerRenter(std::shared_ptr<Colleague> renter) override {
        renter_ = renter;
    }
    void registerLandlord(std::shared_ptr<Colleague> landlord) override {
        landlord_ = landlord;
    }
    void sendRenterMessage(const std::string& message, std::shared_ptr<Colleague> sender) override {
        if (landlord_) {
            landlord_->receiveMessage("租客消息: " + message);
        }
    }
    void sendLandlordMessage(const std::string& message, std::shared_ptr<Colleague> sender) override {
        if (renter_) {
            renter_->receiveMessage("房东回复: " + message);
        }
    }
};

// 具体同事类：租客
class Renter : public Colleague,public std::enable_shared_from_this<Renter> {
public:
    Renter(Mediator* mediator) : Colleague(mediator) {}
    void sendMessage(const std::string& message) override {
        std::cout << "租客发送消息: " << message << std::endl;
        mediator_->sendRenterMessage(message, shared_from_this());
    }
    void receiveMessage(const std::string& message) override {
        std::cout << "租客收到消息: " << message << std::endl;
    }
};

// 具体同事类：房东
class Landlord : public Colleague,std::enable_shared_from_this<Landlord> {
public:
    Landlord(Mediator* mediator) : Colleague(mediator) {}
    void sendMessage(const std::string& message) override {
        std::cout << "房东发送消息: " << message << std::endl;
        mediator_->sendLandlordMessage(message, shared_from_this());
    }
    void receiveMessage(const std::string& message) override {
        std::cout << "房东收到消息: " << message << std::endl;
    }
};

int main() {
    // 创建中介者
    auto mediator = std::make_shared<HouseMediator>();

    // 创建租客和房东
    auto renter = std::make_shared<Renter>(mediator.get());
    auto landlord = std::make_shared<Landlord>(mediator.get());
    mediator->registerRenter(renter);
    mediator->registerLandlord(landlord);

    // 租客发起消息
    renter->sendMessage("我想租南京路附近的房子，预算800元/月");
    // 房东回复
    landlord->sendMessage("南京路100号，70平米，1000元/月，可议价");

    return 0;
}