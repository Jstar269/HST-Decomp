/* 16-byte vector and 4x4 matrix with the by-value operators the game builds on the VFPU helper calls. C++ only.
   Define VEC4_MEMBERWISE_COPY before the include for the objects whose Vec4 has a memberwise copy constructor, and
   VEC4_MEMBER_MULTIPLY for those that multiply two vectors with the member operator. */
#ifndef HST_VEC4_MATH_H
#define HST_VEC4_MATH_H

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
#ifdef VEC4_MEMBERWISE_COPY
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
#endif
#ifdef VEC4_MEMBER_MULTIPLY
    Vec4 operator*(const Vec4 &o) const;
#endif
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the helpers have other addresses there. */
#ifdef HST_SHARING_MAIN
#define Vec4Add FUN_00022440
#define Vec4Sub FUN_0002245c
#define Vec4Scale FUN_000224c0
#define Vec4Cross FUN_00022520
#define Vec4Normalize FUN_00022540
#define Vec4Transform FUN_00022570
#else
#define Vec4Add FUN_00022418
#define Vec4Sub FUN_00022434
#define Vec4Scale FUN_00022498
#define Vec4Cross FUN_000224f8
#define Vec4Normalize FUN_00022518
#define Vec4Transform FUN_00022548
#endif

extern "C" {
Vec4 *Vec4Add(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Sub(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Scale(Vec4 *, const Vec4 *, float);
Vec4 *Vec4Cross(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *Vec4Normalize(Vec4 *, const Vec4 *); /* xyz only */
Vec4 *Vec4Transform(Vec4 *, const Mat4 *, const Vec4 *); /* transform */
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Add(&r, &a, &b);
    return r;
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Sub(&r, &a, &b);
    return r;
}

inline Vec4 operator*(const Vec4 &v, float s)
{
    Vec4 r;
    Vec4Scale(&r, &v, s);
    return r;
}

inline Vec4 Cross(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Cross(&r, &a, &b);
    return r;
}

inline void operator+=(Vec4 &a, const Vec4 &b)
{
    Vec4Add(&a, &a, &b);
}

#ifdef VEC4_MEMBER_MULTIPLY
#ifdef HST_SHARING_MAIN
#define Vec4Multiply FUN_00022478
#else
#define Vec4Multiply FUN_00022450
#endif
extern "C" Vec4 *Vec4Multiply(Vec4 *, const Vec4 *, const Vec4 *); /* component by component */

inline Vec4 Vec4::operator*(const Vec4 &o) const
{
    Vec4 r;
    Vec4Multiply(&r, this, &o);
    return r;
}
#endif

/* Unit direction of v, with w cleared. */
inline void SetDirection(Vec4 &out, const Vec4 &v)
{
    Vec4Normalize(&out, &v);
    out.w = 0.0f;
}

#endif
