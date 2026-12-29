/* Vector and 4x4 matrix with constructors from components and from rows, for the sources that build a matrix in one
   expression (include/hst/vec4_math.h has the plain ones). C++ only. */
#ifndef HST_MAT4_ROWS_H
#define HST_MAT4_ROWS_H

struct Vec4 {
    float x, y, z, w;

    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;

    Mat4(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) : r0(a), r1(b), r2(c), r3(d) {}
};

#endif
