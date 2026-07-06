#include "../exercise.h"

unsigned long long ans[100]={};
unsigned long long fibonacci(int i) {
    switch (i) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            unsigned long long a,b;
            if(ans[i-1]) a=ans[i-1];
            else a=fibonacci(i - 1),ans[i-1]=a;
            if(ans[i-2]) b=ans[i-2];
            else b=fibonacci(i - 2),ans[i-2]=b;

            return a+b;
    }
}

int main(int argc, char **argv) {
    auto FIB20 = fibonacci(20);
    ASSERT(FIB20 == 6765, "fibonacci(20) should be 6765");
    std::cout << "fibonacci(20) = " << FIB20 << std::endl;

    // TODO: 观察错误信息，修改一处，使代码编译运行
    // PS: 编译运行，但是不一定能算出结果……
    constexpr auto ANS_N = 90;
    auto ANS = fibonacci(ANS_N);
    std::cout << "fibonacci(" << ANS_N << ") = " << ANS << std::endl;

    return 0;
}
