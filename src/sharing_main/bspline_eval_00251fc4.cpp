/* HSTMATCH module=hstp_trans_main.prx start=0x00251fc4 end=0x00252470 symbol=FUN_00251fc4 lang=c++ */
/* Reconstruction by an AI agent: port of bspline_eval_00241dbc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4 operator+(const Vec4 &o) const;
    Vec4 operator*(float s) const;
} __attribute__((aligned(16)));

extern "C" {
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
}

inline Vec4 Vec4::operator+(const Vec4 &b) const
{
    Vec4 r;
    FUN_00022440(&r, this, &b);
    return r;
}

inline Vec4 Vec4::operator*(float s) const
{
    Vec4 r;
    FUN_000224c0(&r, this, s);
    return r;
}

#define SIXTH 0.16666667f

/* Point and tangent of the uniform cubic B-spline through the control points p0..p3 at t. */
extern "C" void FUN_00251fc4(void *, Vec4 *point, Vec4 *tangent, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d, float t)
{
    Vec4 p0 = *a;
    Vec4 p1 = *b;
    Vec4 p2 = *c;
    Vec4 p3 = *d;
    *point = p0 * (SIXTH * (1.0f + (t * (-t * t) + 3.0f * t * t - 3.0f * t))) +
             p1 * (SIXTH * (4.0f + (t * (3.0f * t * t) - 6.0f * t * t))) +
             p2 * (SIXTH * (1.0f + (3.0f * t + (t * (-3.0f * t * t) + 3.0f * t * t)))) +
             p3 * (SIXTH * (t * (t * t)));
    *tangent = p0 * (SIXTH * (6.0f * t + -3.0f * t * t - 3.0f)) +
               p1 * (SIXTH * (9.0f * t * t - 12.0f * t)) +
               p2 * (SIXTH * (3.0f + (6.0f * t + -9.0f * t * t))) +
               p3 * (SIXTH * (3.0f * t * t));
}
