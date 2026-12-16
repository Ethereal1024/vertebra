#pragma once

namespace vtb
{
template <typename Derived>
class CrtpBase
{
public:
    Derived& derived() {
        return static_cast<Derived&>(*this);
    }

    const Derived& derived() const {
        return static_cast<const Derived&>(*this);
    }
};
}