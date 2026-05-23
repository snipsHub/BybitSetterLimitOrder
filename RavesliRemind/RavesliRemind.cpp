#include <iostream>
#include <unordered_map>
#include <memory>
#include "BybitLimitOrder.h"

static char buffer[1024]; 
struct MyClass
{
    std::string name;
    float price;
    std::string bidType;
    std::string strategy;
};

template<class T>
class MyCls2 
{
private:
    size_t m_value;
    std::string m_name;
    T m_object;
    std::unordered_map<int, std::string> orderPair;
public:
    MyCls2(size_t val , const std::string &name, const T& obj) : m_value(val),m_name(name),m_object(obj) {}
    MyCls2() = default;
    MyClass getObject() { return m_object; }
    void sendPacket()
    {
        if (m_object.strategy == "buy" || m_object.strategy == "sell")
        {
            std::unique_ptr<T> uniquePtrMyCls = std::make_unique<MyClass>(m_object);
            std::cout << "Package send with success!" << std::endl;
            std::cout << "Strategy :" << uniquePtrMyCls->strategy << std::endl;
            std::cout << "Price :" << uniquePtrMyCls->price << std::endl;   
            std::cout << "Name: " << uniquePtrMyCls->name << std::endl; 
            std::cout << "Type of strategy : " << uniquePtrMyCls->bidType << std::endl;
            std::cout << "Address into memory: " << uniquePtrMyCls.get() << std::endl;   
            std::cout <<"Address idk what is that probably on Stack Memory: " << &uniquePtrMyCls << std::endl;       
            orderPair.insert({uniquePtrMyCls->price,uniquePtrMyCls->name});
            if(orderPair.size() != 0)
            {
                for(const auto &iter : orderPair)
                {
                    std::cout << "Price: " << iter.first << "\t" << "Name: " << iter.second << std::endl;           
                }
            }
        }
        else 
        {
            std::cout << "Package got error while Sending" << std::endl;
        }
    }
    ~MyCls2() {};
};

int main()
{
    // Замените на свои реальные ключи!
    std::string apiKey = "ВАШ_API_KEY";
    std::string apiSecret = "ВАШ_API_SECRET";

    // Параметры ордера
    std::string symbol = "BTCUSDT";
    std::string side = "Buy";          // "Buy" или "Sell"
    std::string price = "50000";
    std::string qty = "0.001";

    std::cout << "Отправка лимитного ордера..." << std::endl;
   //3 placeLimitOrder(apiKey, apiSecret, symbol, side, price, qty);
    MyClass* ptr2 = new MyClass{};
    ptr2->bidType = "Market";
    ptr2->strategy = "buy";
    ptr2->name = "BTC";
    ptr2->price = 2232.1;

    MyCls2<MyClass>*ptr0  = new MyCls2<MyClass>(1, "tst",*ptr2);
    ptr0->sendPacket();
    size_t value = ptr0->getObject().price;
    ptr0->getObject().name;
  //  std::cout << "Value: " << *ptr << "\t" << "address stack" << ptr << "\t" << "address Heap" << &ptr << std::endl;
    delete ptr2;
    delete ptr0;
    return 0;

//    std::cout << "Hello World!\n";
}
