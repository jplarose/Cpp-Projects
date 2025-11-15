// src/main.cpp
#include <iostream>
#include <cmath>

#include "math/math.h"

using math::Vec2;
using math::Mat2;

// Helper for floating comparison
bool almost_equal(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

void test_vec2() {
    std::cout << "[Vec2 tests]\n";

    bool all_ok = true;

    {
        Vec2 v;
        if (!(almost_equal(v.x, 0.0) && almost_equal(v.y, 0.0))) {
            std::cout << "  Default constructor FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 v{1.5, -2.0};
        if (!(almost_equal(v.x, 1.5) && almost_equal(v.y, -2.0))) {
            std::cout << "  Parameterized constructor FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 a{1.0, 2.0};
        Vec2 b{3.0, -4.0};
        Vec2 c = a + b; // (4, -2)
        if (!(almost_equal(c.x, 4.0) && almost_equal(c.y, -2.0))) {
            std::cout << "  Addition FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 a{1.0, 2.0};
        Vec2 b{3.0, -4.0};
        Vec2 c = a - b; // (-2, 6)
        if (!(almost_equal(c.x, -2.0) && almost_equal(c.y, 6.0))) {
            std::cout << "  Subtraction FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 v{2.0, -3.0};
        Vec2 r1 = v * 2.5;
        Vec2 r2 = 2.5 * v;
        if (!(almost_equal(r1.x, 5.0) && almost_equal(r1.y, -7.5) &&
              almost_equal(r2.x, 5.0) && almost_equal(r2.y, -7.5))) {
            std::cout << "  Scalar multiplication FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 a{1.0, 2.0};
        Vec2 b{3.0, 4.0};
        double d = dot(a, b); // 11
        if (!almost_equal(d, 11.0)) {
            std::cout << "  Dot product FAILED\n";
            all_ok = false;
        }
    }

    {
        Vec2 v{3.0, 4.0};
        double len = length(v); // 5
        if (!almost_equal(len, 5.0)) {
            std::cout << "  Length FAILED\n";
            all_ok = false;
        }
    }

    if (all_ok) {
        std::cout << "  All Vec2 tests PASSED\n";
    }
}

void test_mat2() {
    std::cout << "[Mat2 tests]\n";

    bool all_ok = true;

    {
        Mat2 m;
        Mat2 id = Mat2::identity();
        if (!(almost_equal(m.m00, 1.0) && almost_equal(m.m01, 0.0) &&
              almost_equal(m.m10, 0.0) && almost_equal(m.m11, 1.0))) {
            std::cout << "  Default constructor FAILED\n";
            all_ok = false;
        }
        if (!(almost_equal(id.m00, 1.0) && almost_equal(id.m01, 0.0) &&
              almost_equal(id.m10, 0.0) && almost_equal(id.m11, 1.0))) {
            std::cout << "  identity() FAILED\n";
            all_ok = false;
        }
    }

    {
        Mat2 m{1.0, 2.0, 3.0, 4.0};
        if (!(almost_equal(m.m00, 1.0) && almost_equal(m.m01, 2.0) &&
              almost_equal(m.m10, 3.0) && almost_equal(m.m11, 4.0))) {
            std::cout << "  Custom constructor FAILED\n";
            all_ok = false;
        }
    }

    {
        Mat2 m{1.0, 2.0, 3.0, 4.0};
        Vec2 v{5.0, 6.0};
        Vec2 r = m * v; // (17, 39)
        if (!(almost_equal(r.x, 17.0) && almost_equal(r.y, 39.0))) {
            std::cout << "  Mat2 * Vec2 FAILED\n";
            all_ok = false;
        }
    }

    {
        Mat2 a{1.0, 2.0, 3.0, 4.0};
        Mat2 b{5.0, 6.0, 7.0, 8.0};
        Mat2 c = a * b;
        if (!(almost_equal(c.m00, 19.0) && almost_equal(c.m01, 22.0) &&
              almost_equal(c.m10, 43.0) && almost_equal(c.m11, 50.0))) {
            std::cout << "  Mat2 * Mat2 FAILED\n";
            all_ok = false;
        }
    }

    {
        Mat2 m{1.0, 2.0, 3.0, 4.0};
        double det = determinant(m);   // -2
        Mat2 id = Mat2::identity();
        double det_id = determinant(id); // 1

        if (!almost_equal(det, -2.0)) {
            std::cout << "  determinant (general) FAILED\n";
            all_ok = false;
        }
        if (!almost_equal(det_id, 1.0)) {
            std::cout << "  determinant(identity) FAILED\n";
            all_ok = false;
        }
    }

    if (all_ok) {
        std::cout << "  All Mat2 tests PASSED\n";
    }
}

void interactive_menu() {
    while (true) {
        std::cout << "\n[Interactive mode]\n";
        std::cout << "1) Add two Vec2\n";
        std::cout << "2) Multiply Mat2 * Vec2\n";
        std::cout << "0) Quit\n";
        std::cout << "Choice: ";
        int choice;
        if (!(std::cin >> choice)) {
            return;
        }

        if (choice == 0) {
            return;
        } else if (choice == 1) {
            double ax, ay, bx, by;
            std::cout << "Enter ax ay: ";
            std::cin >> ax >> ay;
            std::cout << "Enter bx by: ";
            std::cin >> bx >> by;

            Vec2 a{ax, ay};
            Vec2 b{bx, by};
            Vec2 c = a + b;
            std::cout << "a + b = " << c << "\n";
        } else if (choice == 2) {
            double m00, m01, m10, m11;
            double vx, vy;
            std::cout << "Enter m00 m01 m10 m11: ";
            std::cin >> m00 >> m01 >> m10 >> m11;
            std::cout << "Enter vx vy: ";
            std::cin >> vx >> vy;

            Mat2 m{m00, m01, m10, m11};
            Vec2 v{vx, vy};
            Vec2 r = m * v;
            std::cout << "m * v = " << r << "\n";
        } else {
            std::cout << "Unknown choice.\n";
        }
    }
}

int main() {
    std::cout << "Running tests...\n";
    test_vec2();
    test_mat2();

    interactive_menu();

    return 0;
}
