#include <iostream>
#include <exception>
#include <stdexcept>

int main()
{
    try {
        throw std::runtime_error{ "File access failed" };
    }
    catch (...) {
        std::nested_exception ne;

        try {
            ne.rethrow_nested();
        }
        catch (const std::exception& ex) {
            std::cout << ex.what() << '\n';
        }
    }
}
