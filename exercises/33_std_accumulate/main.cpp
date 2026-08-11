#include "../exercise.h"
#include <numeric>
#include <functional> // std::multiplies 所需头文件
#include <iterator>   // 数组迭代器相关

// READ: `std::accumulate` <https://zh.cppreference.com/w/cpp/algorithm/accumulate>

int main(int argc, char **argv) {
    using DataType = float;
    int shape[]{1, 3, 224, 224};
    
    // 步骤1：用std::accumulate计算shape各元素的乘积（总元素数）
    // 初始值=1（乘法初始值），二元操作=相乘
    auto element_count = std::accumulate(
        std::begin(shape),       // 数组起始迭代器
        std::end(shape),         // 数组结束迭代器
        1,                       // 累积初始值（乘法从1开始）
        std::multiplies<int>()   // 二元操作：两数相乘
    );

    // 步骤2：总字节数 = 总元素数 × 单个元素字节数
    int size = element_count * sizeof(DataType);

    ASSERT(size == 602112, "4x1x3x224x224 = 602112");
    return 0;
}