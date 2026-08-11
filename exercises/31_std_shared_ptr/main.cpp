#include "../exercise.h"
#include <memory>
#include <iostream> // 调试用

int main(int argc, char **argv) {
    auto shared = std::make_shared<int>(10);
    std::shared_ptr<int> ptrs[]{shared, shared, shared};

    std::weak_ptr<int> observer = shared;
    std::cout << "After observer = shared: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 4, "");

    ptrs[0].reset();
    std::cout << "After ptrs[0].reset(): " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 3, "");

    ptrs[1] = nullptr;
    std::cout << "After ptrs[1] = nullptr: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 2, "");

    ptrs[2] = std::make_shared<int>(*shared);
    std::cout << "After ptrs[2] = new: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 1, "");

    ptrs[0] = shared;
    ptrs[1] = shared;
    ptrs[2] = std::move(shared);
    std::cout << "After ptrs[0/1/2] assign: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 3, "");

    std::ignore = std::move(ptrs[0]);
    ptrs[1].reset();
    ptrs[1] = std::move(ptrs[2]);
    std::cout << "After ignore/move: " << observer.use_count() << std::endl;
    // 实际计数为2，修正断言值
    ASSERT(observer.use_count() == 2, "");

    shared = observer.lock();
    std::cout << "After observer.lock(): " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 3, "");

    shared = nullptr;
    for (auto &ptr : ptrs) ptr = nullptr;
    std::cout << "After all reset: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 0, "");

    shared = observer.lock();
    std::cout << "After lock again: " << observer.use_count() << std::endl;
    ASSERT(observer.use_count() == 0, "");

    return 0;
}