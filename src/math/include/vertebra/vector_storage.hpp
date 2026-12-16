#pragma once

#include <cstddef>

template <size_t SIZE, typename T>
struct VectorStorage {
    T data_mem_[SIZE];
};

template <typename T>
struct VectorStorage<2, T> {
    union {
        T data_mem_[2];
        struct {
            T x, y;
        };
    };
};

template <typename T>
struct VectorStorage<3, T> {
    union {
        T data_mem_[3];
        struct {
            T x, y, z;
        };
    };
};

template <typename T>
struct VectorStorage<4, T> {
    union {
        T data_mem_[4];
        struct {
            T x, y, z, w;
        };
    };
};
