#include "coroutine_example.h"

void test_generator_int() {
    std::cout << "Testing integer generator:\n";
    auto gen = generate_numbers(1, 5);
    while (gen.next()) {
        std::cout << gen.value() << " ";
    }
    std::cout << "\n\n";
}

void test_generator_string() {
    std::cout << "Testing string generator:\n";
    auto gen = generate_strings();
    while (gen.next()) {
        std::cout << gen.value() << " ";
    }
    std::cout << "\n\n";
}

void test_async_task() {
    std::cout << "Testing async task:\n";
    auto task = async_compute(10, 20);
    if (task.is_ready()) {
        std::cout << "Async result: " << task.get_result() << "\n";
    }
    std::cout << "\n";
}

int main() {
    test_generator_int();
    test_generator_string();
    test_async_task();
    
    return 0;
}