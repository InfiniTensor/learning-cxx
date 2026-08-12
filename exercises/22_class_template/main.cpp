#include "../exercise.h"
#include <cstring>
// READ: 类模板 <https://zh.cppreference.com/w/cpp/language/class_template>

template<class T>
struct Tensor4D {
    unsigned int shape[4];
    T *data;

    Tensor4D(unsigned int const shape_[4], T const *data_) {
        unsigned int size = 1;
        // TODO: 填入正确的 shape 并计算 size
        for(int i=0;i<4;++i){
            shape[i]=shape_[i];
            size *=shape_[i];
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

    // 这个加法需要支持“单向广播”。
    // 具体来说，`others` 可以具有与 `this` 不同的形状，形状不同的维度长度必须为 1。
    // `others` 长度为 1 但 `this` 长度不为 1 的维度将发生广播计算。
    // 例如，`this` 形状为 `[1, 2, 3, 4]`，`others` 形状为 `[1, 2, 1, 4]`，
    // 则 `this` 与 `others` 相加时，3 个形状为 `[1, 2, 1, 4]` 的子张量各自与 `others` 对应项相加。
    //让形状不同、但逻辑上兼容的 Tensor 可以直接进行运算，而不需要人工复制数据把它们变成相同形状。
    Tensor4D &operator+=(Tensor4D const &others) {
        // TODO: 实现单向广播的加法
        for(int i = 0;i<4;++i){
            ASSERT(
                others.shape[i] == shape[i] || others.shape[i] ==1,
                "Shape mismatch"
            );
        }
        for (unsigned int i0 = 0; i0 < shape[0]; ++i0) {
        for (unsigned int i1 = 0; i1 < shape[1]; ++i1) {
            for (unsigned int i2 = 0; i2 < shape[2]; ++i2) {
                for (unsigned int i3 = 0; i3 < shape[3]; ++i3) {

                    // this 的一维下标
                    unsigned int index =
                        ((i0 * shape[1] + i1) * shape[2] + i2) * shape[3] + i3;

                    // others 对应的四维坐标
                    unsigned int j0 = others.shape[0] == 1 ? 0 : i0;
                    unsigned int j1 = others.shape[1] == 1 ? 0 : i1;
                    unsigned int j2 = others.shape[2] == 1 ? 0 : i2;
                    unsigned int j3 = others.shape[3] == 1 ? 0 : i3;

                    // others 的一维下标
                    unsigned int other_index =
                        ((j0 * others.shape[1] + j1)
                            * others.shape[2] + j2)
                            * others.shape[3] + j3;

                    data[index] += others.data[other_index];
                }
            }
        }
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



//                 Tensor4D<T>
//                      │
//         ┌────────────┴────────────┐
//         │                         │
//       shape                     data
//    [1,2,3,4]                      │
//         │                         ↓
//         │                 new T[24]
//         │                         │
//         │                  [1 2 3 ... 24]
//         │
//         ↓
//    描述数据形状


// Tensor4D<int>       → int Tensor
// Tensor4D<float>     → float Tensor
// Tensor4D<double>    → double Tensor


// t0 += t1
//      │
//      ↓
// operator+=(const Tensor4D& others)
//      │
//      ├── shape 相同 → 逐元素相加
//      │
//      └── 某些 others.shape[i] == 1
//                   ↓
//                 广播
//                   ↓
//               再逐元素相加