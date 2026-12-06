#include <iostream>       
#include <exception>      
#include <stdexcept>      

void print_exception(std::exception_ptr current)
{
    if (!current) {
        return;
    }

    try {
        std::rethrow_exception(current);
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';

        if (const auto* nested =
            dynamic_cast<const std::nested_exception*>(&e)) {
            if (auto inner = nested->nested_ptr()) {
                std::cerr << "nested: ";
                print_exception(inner);  // Recursive call
            }
        }
    }
    catch (const std::nested_exception& e) {
        std::cerr << "[exception outside the std::exception hierarchy]\n";

        if (auto inner = e.nested_ptr()) {
            std::cerr << "nested: ";
            print_exception(inner);  // Recursive call
        }
    }
    catch (...) {
        std::cerr << "[unrecognized exception type]\n";
    }
}

void baz()
{
    throw std::runtime_error("exception from baz");
}

// throws an exception nested in another:
void bar()
{
    try {
        baz();
    }
    catch (const std::exception&) {
        std::throw_with_nested(std::runtime_error("exception from bar"));
    }
}

void foo()
{
    try {
        bar();
    }
    catch (const std::exception&) {
        std::throw_with_nested(std::runtime_error("exception from foo"));
    }
}

int main()
{
    try {
        foo();
    }
    catch (...) {
        print_exception(std::current_exception());
    }
}
