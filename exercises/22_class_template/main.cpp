#include "../exercise.h"
#include <cstring>

// READ: 类模板 <https://zh.cppreference.com/w/cpp/language/class_template>

template<class T>
struct Tensor4D {
    unsigned int shape[4];
    T *data;

    Tensor4D(unsigned int const shape_[4], T const *data_) {
        unsigned int size = 1;

        for (unsigned int i = 0; i < 4; ++i) {
            shape[i] = shape_[i];
            size *= shape[i];
        }

        data = new T[size];
        std::memcpy(data, data_, size * sizeof(T));
    }

    ~Tensor4D() {
        delete[] data;
    }

    // 为了保持简单，禁止复制和移动
    Tensor4D(Tensor4D const &) = delete;
    Tensor4D(Tensor4D &&) noexcept = delete;

    Tensor4D &operator+=(Tensor4D const &others) {
        // 检查是否满足单向广播规则：
        // others 的每个维度必须等于 this，或者等于 1。
        for (unsigned int dim = 0; dim < 4; ++dim) {
            ASSERT(
                others.shape[dim] == shape[dim] ||
                    others.shape[dim] == 1,
                "Shapes cannot be broadcast"
            );
        }

        unsigned int total_size =
            shape[0] * shape[1] * shape[2] * shape[3];

        for (unsigned int index = 0; index < total_size; ++index) {
            // 将 this 的线性下标转换为四维坐标。
            unsigned int remaining = index;

            unsigned int i3 = remaining % shape[3];
            remaining /= shape[3];

            unsigned int i2 = remaining % shape[2];
            remaining /= shape[2];

            unsigned int i1 = remaining % shape[1];
            remaining /= shape[1];

            unsigned int i0 = remaining;

            // others 中长度为 1 的维度使用坐标 0。
            unsigned int o0 = others.shape[0] == 1 ? 0 : i0;
            unsigned int o1 = others.shape[1] == 1 ? 0 : i1;
            unsigned int o2 = others.shape[2] == 1 ? 0 : i2;
            unsigned int o3 = others.shape[3] == 1 ? 0 : i3;

            // 将 others 的四维坐标重新转换为线性下标。
            unsigned int other_index =
                ((o0 * others.shape[1] + o1) *
                     others.shape[2] +
                 o2) *
                    others.shape[3] +
                o3;

            data[index] += others.data[other_index];
        }

        return *this;
    }
};

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    {
        unsigned int shape[]{1, 2, 3, 4};
        // clang-format off
        int data[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        auto t0 = Tensor4D(shape, data);
        auto t1 = Tensor4D(shape, data);
        t0 += t1;
        for (auto i = 0u; i < sizeof(data) / sizeof(*data); ++i) {
            ASSERT(t0.data[i] == data[i] * 2, "Tensor doubled by plus its self.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        float d0[]{
            1, 1, 1, 1,
            2, 2, 2, 2,
            3, 3, 3, 3,

            4, 4, 4, 4,
            5, 5, 5, 5,
            6, 6, 6, 6};
        // clang-format on
        unsigned int s1[]{1, 2, 3, 1};
        // clang-format off
        float d1[]{
            6,
            5,
            4,

            3,
            2,
            1};
        // clang-format on

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == 7.f, "Every element of t0 should be 7 after adding t1 to it.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        double d0[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        unsigned int s1[]{1, 1, 1, 1};
        double d1[]{1};

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == d0[i] + 1, "Every element of t0 should be incremented by 1 after adding t1 to it.");
        }
    }
}