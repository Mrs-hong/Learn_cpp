#include <coroutine>
#include <iostream>
#include <optional>

template<typename T>
class Generator {
public:
    struct promise_type {
        T current_value;

        Generator get_return_object() {
            return Generator{std::coroutine_handle<promise_type>::from_promise(*this)};
        }

        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        
        std::suspend_always yield_value(T v) {
            current_value = v;
            return {};
        }

        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };

    using handle_type = std::coroutine_handle<promise_type>;

    explicit Generator(handle_type h) : coro_handle(h) {}
    ~Generator() { if (coro_handle) coro_handle.destroy(); }

    Generator(Generator&& other) noexcept 
        : coro_handle(other.coro_handle) {
        other.coro_handle = nullptr;
    }

    std::optional<T> next() {
        if (!coro_handle || coro_handle.done()) {
            return std::nullopt;
        }
        coro_handle.resume();
        if (coro_handle.done()) {
            return std::nullopt;
        }
        return coro_handle.promise().current_value;
    }

private:
    handle_type coro_handle;
};

// 使用：斐波那契数列生成器
Generator<int> fibonacci(int max) {
    int a = 0, b = 1;
    co_yield a;
    co_yield b;
    
    while (a + b < max) {
        int next = a + b;
        co_yield next;
        a = b;
        b = next;
    }
}

int main() {
    auto fib = fibonacci(100);
    while (auto val = fib.next()) {
        std::cout << *val << " ";
    }
    // 输出: 0 1 1 2 3 5 8 13 21 34 55 89
    return 0;
}