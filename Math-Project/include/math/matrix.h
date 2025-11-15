#pragma once

#include "math/vector.h"

namespace math {

struct Mat2 {
    // Row-major:
    // [ m00  m01 ]
    // [ m10  m11 ]
    double m00, m01;
    double m10, m11;

    Mat2();  // default: identity
    Mat2(double m00, double m01, double m10, double m11);

    static Mat2 identity();
};

// Matrix * vector
Vec2 operator*(const Mat2& m, const Vec2& v);

// Matrix * matrix
Mat2 operator*(const Mat2& a, const Mat2& b);

// Determinant
double determinant(const Mat2& m);

}
