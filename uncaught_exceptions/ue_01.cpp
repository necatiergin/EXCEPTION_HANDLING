#include <iostream>
#include <exception>

struct Myclass {
    ~Myclass()
    {
        std::cout << "destructor: "
            << std::uncaught_exceptions() << '\n';
    }
};

void foo()
{
    Myclass m;
    throw 123;
}

int main()
{
    try {
        foo();
    }
    catch (int) {
        std::cout << "handler   : "
            << std::uncaught_exceptions() << '\n';
    }
}
