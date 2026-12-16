#pragma once

#include "crtp.hpp"

namespace vtb
{
template <typename T, typename Derived>
class DataAccess : public CrtpBase<Derived> {
    using Base = CrtpBase<Derived>;
public:
    using Base::derived;

    T* data() {
        return derived().data_impl();
    }

    const T* data() const {
        return derived().data_impl();
    }
};
}