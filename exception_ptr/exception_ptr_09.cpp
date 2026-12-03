#include <iostream>
#include <exception>

struct MyException {
    MyException()
    {
        std::cout << "default constructor\n";
    }

    MyException(const MyException&)
    {
        std::cout << "copy constructor\n";
    }

    ~MyException()
    {
        std::cout << "destructor\n";
    }
};

int main()
{
    auto ep1 = std::make_exception_ptr(MyException{});

    std::cout << "--- copying exception_ptr ---\n";

    auto ep2 = ep1;
    auto ep3 = ep2;

    std::cout << "--- resetting ep1 ---\n";
    ep1 = nullptr;

    std::cout << "--- resetting ep2 ---\n";
    ep2 = nullptr;

    std::cout << "--- resetting ep3 ---\n";
    ep3 = nullptr;

    std::cout << "--- end of main ---\n";
}
