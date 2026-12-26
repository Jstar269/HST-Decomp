/* 4x4 matrix as an array of rows whose copies go component by component, for the sources whose code shows such copies
   (include/hst/vec4_math.h has the matrix with four row members). C++ only. */
#ifndef HST_MAT4_ROWS_H
#define HST_MAT4_ROWS_H

struct Vec4 {
    float x, y, z, w;

    Vec4() {}
    Vec4(const Vec4 &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Vec4 &operator=(const Vec4 &v) { x = v.x; y = v.y; z = v.z; w = v.w; return *this; }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r[4];

    Mat4() {}
    Mat4(const Mat4 &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

#endif
