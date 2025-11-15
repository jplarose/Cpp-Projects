#pragma once

#include <ostream>

namespace math {

struct Vec2 {
    double x;
    double y;

    Vec2();                          // default: (0, 0)
    Vec2(double x, double y);
};

// Basic arithmetic
Vec2 operator+(const Vec2& a, const Vec2& b);
Vec2 operator-(const Vec2& a, const Vec2& b);
Vec2 operator*(const Vec2& v, double scalar);
Vec2 operator*(double scalar, const Vec2& v);

// Dot product and length
double dot(const Vec2& a, const Vec2& b);
double length(const Vec2& v);

// For printing, e.g. (x, y)
std::ostream& operator<<(std::ostream& os, const Vec2& v);

}
