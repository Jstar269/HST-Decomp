/* HSTMATCH module=hstp_trans_main.prx start=0x00253b30 end=0x00254390 symbol=FUN_00253b30 lang=c++ */
/* Reconstruction by an AI agent: port of camera_transform_00243928.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/path_walker.h"

extern "C" {
extern const Mat4 DAT_002cc260;  /* identity */
void FUN_0001d5e4(Mat4 *, const Vec4 *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_00055b64(Pose *, const Mat4 *);
void FUN_00059f10(Pose *);
}

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &a, s);
    return r;
}

static inline Vec4 &operator*=(Vec4 &a, float s)
{
    a = a * s;
    return a;
}

static inline Vec4 PerFrame(const Vec4 &perSecond, float frame)
{
    return perSecond * frame;
}

static inline Vec4 Normalize(const Vec4 &a)
{
    Vec4 r;
    FUN_00022540(&r, &a);
    r.w = 0.0f;
    return r;
}

static inline float Length(const Vec4 &a)
{
    return FUN_00022e6c(FUN_00022500(&a, &a));
}

static inline void Scale(Vec4 &v, const Vec4 &s)
{
    FUN_00022478(&v, &v, &s);
}

/* Moves the figure along its path and turns its model into the direction of the walk. */
extern "C" void FUN_00253b30(Walker *self)
{
    Vec4 delta = *self->points[1] - *self->points[0];
    float distance = Length(delta);
    Vec4 dir = Normalize(delta);
    if (self->mode == 6 && self->aim) {
        delta = *self->points[0] - self->pos;
        self->dir = Normalize(delta);
        dir = self->dir;
        dir.y = -self->drop;
    } else if (self->mode == 6) {
        dir = self->dir;
        dir.y = -self->drop;
    }
    if (self->mode == 1)
        dir.y = -self->drop;
    dir = Normalize(dir);
    Mat4 mat;
    Vec4 move = dir;
    Mat4 out;
    Mat4 look;
    FUN_0001d5e4(&look, &move);
    mat = look;
    if (self->mode == 1 || self->mode == 6) {
        if (self->mode == 6) {
            move = move * (distance / self->frames);
            self->pos = self->pos + move;
        } else {
            move *= self->speed;
            self->pos = self->pos + PerFrame(move * 1.0f, 1.0f / 30.0f);
        }
        mat.pos = self->pos;
    } else {
        self->pos = *self->points[0] + delta * ((float)self->count / (float)self->frames);
    }
    mat.pos = self->pos;
    if (self->kind == 1 || self->kind == 5 || self->kind == 15 || self->kind == 18 || self->kind == 32
        || self->kind == 21 || self->kind == 23) {
        FUN_00055b64(&self->pose, &DAT_002cc260);
        mat.pos = self->pos * 100.0f;
        Scale(mat.x, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
        Scale(mat.y, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
        Scale(mat.z, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
        Scale(mat.pos, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
        out = mat;
        self->pose.SetMat(self->bodyMat, out);
        Mat4 mark = DAT_002cc260;
        mark.pos = self->pos * 100.0f;
        mark.pos.x = -mark.pos.x;
        mark.pos.y = 10.0f;
        out = mark;
        self->pose.SetMat(self->markMat, out);
        FUN_00059f10(&self->pose);
    } else {
        FUN_00055b64(&self->pose, &mat);
    }
}
