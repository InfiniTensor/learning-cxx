#include "../exercise.h"
#include <vector>

using udim = unsigned int;

std::vector<udim> strides(std::vector<udim> const &shape) {
    std::vector<udim> strides(shape.size());
    udim current_stride = 1;
    // 分开声明迭代器：it是只读，st_it是可写
    auto it = shape.rbegin();
    auto st_it = strides.rbegin();
    for (; it != shape.rend(); ++it, ++st_it) {
        *st_it = current_stride;       // 对strides写操作，st_it是可写迭代器
        current_stride *= *it;         // 对shape读操作，it是只读迭代器
    }
    return strides;
}

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    ASSERT((strides({2, 3, 4}) == std::vector<udim>{12, 4, 1}), "Make this assertion pass.");
    ASSERT((strides({3, 4, 5}) == std::vector<udim>{20, 5, 1}), "Make this assertion pass.");
    ASSERT((strides({1, 3, 224, 224}) == std::vector<udim>{150528, 50176, 224, 1}), "Make this assertion pass.");
    ASSERT((strides({7, 1, 1, 1, 5}) == std::vector<udim>{5, 5, 5, 5, 1}), "Make this assertion pass.");
    return 0;
}