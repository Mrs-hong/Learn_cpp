#ifndef COROUTINE_EXAMPLE_H
#define COROUTINE_EXAMPLE_H

#include <coroutine>
#include <iostream>
#include <optional>

template <typename T>
struct Generator {
    struct promise_type {
        std::optional<T> value;
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        Generator get_return_object() noexcept {
            return Generator{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        void return_void() noexcept {}
        template <typename U>
        std::suspend_always yield_value(U&& val) noexcept {
            value = std::forward<U>(val);
            return {};
        }
        void unhandled_exception() noexcept { std::terminate(); }
    };

    std::coroutine_handle<promise_type> handle;

    Generator(std::coroutine_handle<promise_type> h) noexcept : handle(h) {}
    ~Generator() { if (handle) handle.destroy(); }

    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;

    Generator(Generator&& other) noexcept : handle(other.handle) {
        other.handle = nullptr;
    }
    Generator& operator=(Generator&& other) noexcept {
        if (handle) handle.destroy();
        handle = other.handle;
        other.handle = nullptr;
        return *this;
    }

    bool next() noexcept {
        if (!handle || handle.done()) return false;
        handle.resume();
        return !handle.done();
    }

    T& value() noexcept { return *handle.promise().value; }
};

Generator<int> generate_numbers(int start, int end);

Generator<std::string> generate_strings();

struct AsyncTask {
    struct promise_type {
        std::optional<int> result;
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        AsyncTask get_return_object() noexcept {
            return AsyncTask{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        void return_value(int val) noexcept { result = val; }
        void unhandled_exception() noexcept { std::terminate(); }
    };

    std::coroutine_handle<promise_type> handle;

    AsyncTask(std::coroutine_handle<promise_type> h) noexcept : handle(h) {}
    ~AsyncTask() { if (handle) handle.destroy(); }

    AsyncTask(const AsyncTask&) = delete;
    AsyncTask& operator=(const AsyncTask&) = delete;

    AsyncTask(AsyncTask&& other) noexcept : handle(other.handle) {
        other.handle = nullptr;
    }
    AsyncTask& operator=(AsyncTask&& other) noexcept {
        if (handle) handle.destroy();
        handle = other.handle;
        other.handle = nullptr;
        return *this;
    }

    bool is_ready() const noexcept { return handle && handle.done(); }
    int get_result() const noexcept { return *handle.promise().result; }
};

AsyncTask async_compute(int a, int b);

#endif