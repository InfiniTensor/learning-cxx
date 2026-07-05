#include "../exercise.h"

class DynFibonacci {
    size_t *cache;
    int cached;

public:
    DynFibonacci(int capacity)
        : cache(new size_t[capacity]), cached(1) {
        ASSERT(capacity >= 2, "capacity should be at least 2");
        cache[0] = 0;
        cache[1] = 1;
    }

    // 深拷贝
    DynFibonacci(DynFibonacci const &other)
        : cache(new size_t[other.cached + 1]),
          cached(other.cached) {
        for (int i = 0; i <= cached; ++i) {
            cache[i] = other.cache[i];
        }
    }

    ~DynFibonacci() {
        delete[] cache;
    }

    size_t get(int i) {
        ASSERT(i >= 0, "i should not be negative");

        for (; cached < i; ++cached) {
            cache[cached + 1] =
                cache[cached] + cache[cached - 1];
        }

        return cache[i];
    }

    // 不要修改
    size_t get(int i) const {
        if (i <= cached) {
            return cache[i];
        }
        ASSERT(false, "i out of range");
    }
};

int main(int argc, char **argv) {
    DynFibonacci fib(12);

    ASSERT(
        fib.get(10) == 55,
        "fibonacci(10) should be 55"
    );

    DynFibonacci const fib_ = fib;

    ASSERT(
        fib_.get(10) == fib.get(10),
        "Object cloned"
    );

    return 0;
}