#include "../exercise.h"
#include <array>
#include <cstring>

// READ: std::array <https://zh.cppreference.com/w/cpp/container/array>

// TODO: 将下列 `?` 替换为正确的代码
int main(int argc, char **argv) {
    {
        std::array<int, 5> arr{{1, 2, 3, 4, 5}};
        ASSERT(arr.size() == 5, "Fill in the correct value."); // size()返回元素个数
        ASSERT(sizeof(arr) == 5 * sizeof(int), "Fill in the correct value."); // 总字节数=5×4=20
        int ans[]{1, 2, 3, 4, 5};
        ASSERT(std::memcmp(arr.data(), ans, sizeof(arr)) == 0, "Fill in the correct values."); // data()取指针，sizeof(arr)是比较的字节数
    }
    {
        std::array<double, 8> arr;
        ASSERT(arr.size() == 8, "Fill in the correct value."); // size()返回元素个数
        ASSERT(sizeof(arr) == 8 * sizeof(double), "Fill in the correct value."); // 总字节数=8×8=64
    }
    {
        std::array<char, 21> arr{"Hello, InfiniTensor!"};
        ASSERT(arr.size() == 21, "Fill in the correct value."); // size()返回元素个数
        ASSERT(sizeof(arr) == 21 * sizeof(char), "Fill in the correct value."); // 总字节数=21×1=21
        ASSERT(std::strcmp(arr.data(), "Hello, InfiniTensor!") == 0, "Fill in the correct value."); // data()取字符串指针
    }
    return 0;
}