/* HSTMATCH module=hstp_trans_main.prx start=0x0028dfe4 end=0x0028e450 symbol=FUN_0028dfe4 lang=c++ */
/* Reconstruction by an AI agent: port of view_orbit_step_0027cc74.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/view_orbit.h"

typedef PrizeVec4 Vec4;

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

#define DEG_TO_RAD 0.017453292f
#define PI 3.1415927f

extern "C" {
extern Mat4 DAT_002cc260;
extern SceneView *DAT_003da704;
extern float DAT_003a73e8;
extern float DAT_003a73ec;
extern float DAT_003a73f0;
void FUN_0001cd04(Vec4 *, const Vec4 *, float);
void FUN_0001cdb0(Mat4 *, const Vec4 *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
void FUN_00022598(Mat4 *, const Mat4 *, const Mat4 *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

inline Vec4 operator*(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

inline void Move(Vec4 &p, const Vec4 &step)
{
    FUN_00022440(&p, &p, &step);
}

inline Vec4 Direction(const Vec4 &v)
{
    Vec4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

inline void Normalize(Vec4 &v)
{
    FUN_00022540(&v, &v);
    v.w = 0.0f;
}

/* Rebuilds a right-angled basis from the forward and up rows. */
inline void Orthogonalize(Mat4 &m)
{
    Normalize(m.r2);
    FUN_00022520(&m.r0, &m.r1, &m.r2);
    Normalize(m.r0);
    FUN_00022520(&m.r1, &m.r2, &m.r0);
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

extern "C" void FUN_0028dfe4(ViewOrbit *self)
{
    Mat4 m = DAT_002cc260;
    Vec4 center;
    m.r3 = DAT_003da704->pos;
    m.r2 = DAT_003da704->forward;
    m.r1 = DAT_003da704->up;
    Orthogonalize(m);
    if (self->left > 0) {
        self->left--;
        center = m.r3 + m.r2 * DAT_003a73f0;
        float reach = DAT_003a73e8 * self->power * ((float)self->left / (float)self->total);
        self->angle = WrapAngle(self->angle + DEG_TO_RAD * DAT_003a73ec);
        Vec4 quat;
        FUN_0001cd04(&quat, &m.r2, self->angle);
        Mat4 turn;
        FUN_0001cdb0(&turn, &quat);
        Mat4 view;
        FUN_00022598(&view, &turn, &m);
        Slide(m, view.r1, reach);
        DAT_003da704->pos = m.r3;
        Face(m, center);
        Orthogonalize(m);
        DAT_003da704->forward = m.r2;
        DAT_003da704->up = m.r1;
    }
}
