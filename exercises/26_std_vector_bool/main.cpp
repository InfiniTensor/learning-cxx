#include "../exercise.h"
#include <vector>

// READ: std::vector <https://zh.cppreference.com/w/cpp/container/vector_bool>
// READ: 模板特化 <https://zh.cppreference.com/w/cpp/language/template_specialization>

// TODO: 将下列 `?` 替换为正确的代码
int main(int argc, char **argv) {
    std::vector<bool> vec(100, true);// 构造100个值为true的bool元素
    ASSERT(vec[0], "Make this assertion pass.");
    ASSERT(vec[99], "Make this assertion pass.");
    ASSERT(vec.size() == 100, "Make this assertion pass.");
    // NOTICE: 平台相关！注意 CI:Ubuntu 上的值。
    std::cout << "sizeof(std::vector<bool>) = " << sizeof(std::vector<bool>) << std::endl;
    ASSERT(sizeof(vec) == 40, "Fill in the correct value."); // 64位Ubuntu固定24字节
    {
        vec[20] = false;
        ASSERT(!vec[20], "Fill in `vec[20]` or `!vec[20]`."); // vec[20]已设为false，取反为true
    }
    {
        vec.push_back(false);
        ASSERT(vec.size() == 101, "Fill in the correct value."); // push_back后元素数+1
        ASSERT(!vec[100], "Fill in `vec[100]` or `!vec[100]`."); // 新增元素值为false，取反为true
    }
    {
        auto ref = vec[30];
        ASSERT(ref, "Fill in `ref` or `!ref`"); // ref是vec[30]的代理，初始值为true
        ref = false;
        ASSERT(!ref, "Fill in `ref` or `!ref`"); // ref已设为false，取反为true
        // THINK: WHAT and WHY? 代理对象修改会同步到原vector
        ASSERT(!vec[30], "Fill in `vec[30]` or `!vec[30]`."); // vec[30]被ref修改为false
    }
    return 0;
}