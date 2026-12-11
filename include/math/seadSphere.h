#pragma once

#include <math/seadVector.h>

namespace sead
{
template <typename T>
class Sphere
{
public:
    using ValueType = decltype(T::x);

    Sphere() : mCenter(T::zero), mRadius(0) {}
    Sphere(const T& center, ValueType radius) : mCenter(center), mRadius(radius) {}

    const T& getCenter() const { return mCenter; }
    void setCenter(const T& center) { mCenter = center; }

    ValueType getRadius() const { return mRadius; }
    void setRadius(ValueType radius) { mRadius = radius; }

private:
    T mCenter;
    ValueType mRadius;
};

using Sphere2f = Sphere<sead::Vector2f>;
using Sphere3f = Sphere<sead::Vector3f>;
}  // namespace sead
