#pragma once

#include <cstddef>

template <size_t SIZE, typename T>
struct VectorStorage {
    T data_mem_[SIZE];

    VectorStorage() = default;

    template <typename... Args>
    VectorStorage(T first, Args... rest)
        : data_mem_{first, static_cast<T>(rest)...} {}
};

template <typename T>
struct VectorStorage<2, T> {
    union {
        T data_mem_[2];
        struct {
            T x, y;
        };
    };

    VectorStorage() = default;

    template <typename... Args>
    VectorStorage(T first, Args... rest)
        : data_mem_{first, static_cast<T>(rest)...} {}
};

template <typename T>
struct VectorStorage<3, T> {
    union {
        T data_mem_[3];
        struct {
            T x, y, z;
        };
    };

    VectorStorage() = default;

    template <typename... Args>
    VectorStorage(T first, Args... rest)
        : data_mem_{first, static_cast<T>(rest)...} {}
};

template <typename T>
struct VectorStorage<4, T> {
    union {
        T data_mem_[4];
        struct {
            T x, y, z, w;
        };
    };

    VectorStorage() = default;

    template <typename... Args>
    VectorStorage(T first, Args... rest)
        : data_mem_{first, static_cast<T>(rest)...} {}
};
