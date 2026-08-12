#include "../exercise.h"

// 使用静态缓存，避免重复计算斐波那契数
static unsigned long long fibonacci(int i) {
    // cache[0] = 0，cache[1] = 1
    // cached 表示下一个尚未计算的位置
    static unsigned long long cache[96] = {0, 1};
    static unsigned long long cached = 2;

    // 计算到 cache[i] 为止
    for (; cached <= i; ++cached) {
        cache[cached] = cache[cached - 1] + cache[cached - 2];
    }

    return cache[i];
}

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    ASSERT(fibonacci(0) == 0, "fibonacci(0) should be 0");
    ASSERT(fibonacci(1) == 1, "fibonacci(1) should be 1");
    ASSERT(fibonacci(2) == 1, "fibonacci(2) should be 1");
    ASSERT(fibonacci(3) == 2, "fibonacci(3) should be 2");
    ASSERT(fibonacci(10) == 55, "fibonacci(10) should be 55");

    auto fib90 = fibonacci(90);
    std::cout << "fibonacci(90) = " << fib90 << std::endl;
    ASSERT(
        fib90 == 2880067194370816120,
        "fibonacci(90) should be 2880067194370816120"
    );
    return 0;
}