#include "coroutine_example.h"

Generator<int> generate_numbers(int start, int end) {
    for (int i = start; i <= end; ++i) {
        co_yield i;
    }
}

Generator<std::string> generate_strings() {
    co_yield "Hello";
    co_yield "World";
    co_yield "C++20";
    co_yield "Coroutines";
}

AsyncTask async_compute(int a, int b) {
    int result = a + b;
    co_return result;
}