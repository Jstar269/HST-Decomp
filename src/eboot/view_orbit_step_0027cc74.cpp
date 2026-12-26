/* HSTMATCH module=EBOOT.BIN start=0x0027cc74 end=0x0027d0e0 symbol=FUN_0027cc74 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/view_orbit.h"

typedef PrizeVec4 Vec4;

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

#define DEG_TO_RAD 0.017453292f
#define PI 3.1415927f

extern "C" {
extern Mat4 DAT_002bc410;
extern SceneView *DAT_003313c4;
extern float DAT_002fe6c0;
extern float DAT_002fe6c4;
extern float DAT_002fe6c8;
void FUN_0001d0b8(Vec4 *, const Vec4 *, float);
void FUN_0001d164(Mat4 *, const Vec4 *);
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
void FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022518(Vec4 *, const Vec4 *);
void FUN_00022570(Mat4 *, const Mat4 *, const Mat4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022434(&r, &a, &b);
    return r;
}

inline Vec4 operator*(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
    return r;
}

inline void Move(Vec4 &p, const Vec4 &step)
{
    FUN_00022418(&p, &p, &step);
}

inline Vec4 Direction(const Vec4 &v)
{
    Vec4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

inline void Normalize(Vec4 &v)
{
    FUN_00022518(&v, &v);
    v.w = 0.0f;
}

/* Rebuilds a right-angled basis from the forward and up rows. */
inline void Orthogonalize(Mat4 &m)
{
    Normalize(m.r2);
    FUN_000224f8(&m.r0, &m.r1, &m.r2);
    Normalize(m.r0);
    FUN_000224f8(&m.r1, &m.r2, &m.r0);
    m.r3 = m.r3;
}

inline void Face(Mat4 &m, const Vec4 &target)
{
    m.r2 = Direction(target - m.r3);
    m.r2.w = 0.0f;
}

inline void Slide(Mat4 &m, const Vec4 &dir, float dist)
{
    Move(m.r3, dir * dist);
}

inline float WrapAngle(float a)
{
    return a > PI ? a - 2.0f * PI : a < -PI ? 2.0f * PI + a : a;
}

extern "C" void FUN_0027cc74(ViewOrbit *self)
{
    Mat4 m = DAT_002bc410;
    Vec4 center;
    m.r3 = DAT_003313c4->pos;
    m.r2 = DAT_003313c4->forward;
    m.r1 = DAT_003313c4->up;
    Orthogonalize(m);
    if (self->left > 0) {
        self->left--;
        center = m.r3 + m.r2 * DAT_002fe6c8;
        float reach = DAT_002fe6c0 * self->power * ((float)self->left / (float)self->total);
        self->angle = WrapAngle(self->angle + DEG_TO_RAD * DAT_002fe6c4);
        Vec4 quat;
        FUN_0001d0b8(&quat, &m.r2, self->angle);
        Mat4 turn;
        FUN_0001d164(&turn, &quat);
        Mat4 view;
        FUN_00022570(&view, &turn, &m);
        Slide(m, view.r1, reach);
        DAT_003313c4->pos = m.r3;
        Face(m, center);
        Orthogonalize(m);
        DAT_003313c4->forward = m.r2;
        DAT_003313c4->up = m.r1;
    }
}
