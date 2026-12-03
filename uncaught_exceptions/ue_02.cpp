#include <iostream>
#include <exception>

struct X {
    ~X()
    {
        std::cout << "~X(): "
            << std::uncaught_exceptions() << '\n';
    }
};

struct Y {
    ~Y()
    {
        std::cout << "~Y(): "
            << std::uncaught_exceptions() << '\n';

        try {
            X x;
            throw 3.14;
        }
        catch (double) {
            std::cout << "inner handler: "
                << std::uncaught_exceptions() << '\n';
        }
    }
};

int main()
{
    try {
        Y y;
        throw 123;
    }
    catch (int) {
        std::cout << "outer handler: "
            << std::uncaught_exceptions() << '\n';
    }
}
