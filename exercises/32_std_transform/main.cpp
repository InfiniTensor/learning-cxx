#include "../exercise.h"
#include <algorithm>
#include <string>
#include <vector>

// READ: `std::transform` <https://zh.cppreference.com/w/cpp/algorithm/transform>
// READ: `std::vector::begin` <https://zh.cppreference.com/w/cpp/container/vector/begin>

int main(int argc, char **argv) {
    std::vector<int> val{8, 13, 21, 34, 55};
    // 初始化ans，大小与val一致（确保输出迭代器有足够空间）
    std::vector<std::string> ans(val.size());
    
    // 调用std::transform执行转换：整数×2 → 转为字符串
    std::transform(
        val.begin(),          // 输入起始迭代器
        val.end(),            // 输入结束迭代器
        ans.begin(),          // 输出起始迭代器
        [](int num) {         // 转换函数（lambda表达式）
            return std::to_string(num * 2); // 先×2，再转字符串
        }
    );

    ASSERT(ans.size() == val.size(), "ans size should be equal to val size");
    ASSERT(ans[0] == "16", "ans[0] should be 16");
    ASSERT(ans[1] == "26", "ans[1] should be 26");
    ASSERT(ans[2] == "42", "ans[2] should be 42");
    ASSERT(ans[3] == "68", "ans[3] should be 68");
    ASSERT(ans[4] == "110", "ans[4] should be 110");
    return 0;
}