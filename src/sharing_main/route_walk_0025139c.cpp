/* HSTMATCH module=hstp_trans_main.prx start=0x0025139c end=0x00251fc4 symbol=FUN_0025139c lang=c++ */
/* Reconstruction by an AI agent: port of route_walk_00241194.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/path_walker.h"

struct Replay {
    char pad00[0x58];
    int running;           /* 0x58 */
};

struct Match {
    char pad00[0x3c];
    int state;             /* 0x3c */
    char pad40[0x9c - 0x40];
    Replay *replay;        /* 0x9c */
};

extern "C" {
extern Match *DAT_003e19f0;
extern const Mat4 DAT_002cc260;  /* unit matrix */
Mat4 FUN_0001d5e4(const Vec4 &);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
float FUN_00022500(const Vec4 *, const Vec4 *);
void FUN_00022540(Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_00055b64(Pose *, const Mat4 *);
void FUN_00059f10(Pose *);
void FUN_00251fc4(Walker *, Vec4 *point, Vec4 *tangent, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d, float t);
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

#define UNITS 100.0f       /* of the model in a unit of the court */

/* One step along the way: on a straight line between two points when there are fewer than four of them, on a curve through four
   points otherwise; kind 32 also has a mark on the ground. */
extern "C" void FUN_0025139c(Walker *self)
{
    int count = self->points.size;
    if (self->points.size < 4) {
        Vec4 delta = *self->points[self->part + 1] - *self->points[self->part];
        Vec4 dir = Normalize(delta);
        Mat4 mat = FUN_0001d5e4(dir);
        self->pos = *self->points[self->part] + delta * ((float)self->frame / (float)self->frames);
        mat.pos = self->pos;
        if (self->kind == 32) {
            FUN_00055b64(&self->pose, &DAT_002cc260);
            if (self->kind == 32)
                mat.z = mat.z * -1.0f;
            mat.pos = self->pos * UNITS;
            mat.pos.x = -mat.pos.x;
            mat.pos.y = -mat.pos.y;
            Mat4 out;
            out = mat;
            self->pose.SetMat(self->bodyMat, out);
            Mat4 mark = DAT_002cc260;
            mark.pos = self->pos * UNITS;
            mark.pos.x = -mark.pos.x;
            mark.pos.y = 60.0f;
            out = mark;
            self->pose.SetMat(self->markMat, out);
            FUN_00059f10(&self->pose);
        } else {
            FUN_00055b64(&self->pose, &mat);
        }
        self->frame++;
        if (self->frame >= self->frames) {
            self->frame = 0;
            self->part++;
            if (self->part + 1 >= self->points.size)
                self->part = 0;
        }
    } else {
        float time = Length(*self->points[(self->part + 1) % (count - 1) + 1] - *self->points[(self->part + 2) % (count - 1) + 1])
            / self->speed;
        Vec4 point;
        Vec4 tangent;
        if (self->mode == 6) {
            int a = self->part % count;
            if (a == 0)
                a = 1;
            int b = (self->part + 1) % count;
            if (b == 0)
                b = 1;
            int c = (self->part + 2) % count;
            if (c == 0)
                c = 1;
            int d = (self->part + 3) % count;
            if (d == 0)
                d = 1;
            FUN_00251fc4(self, &point, &tangent, self->points[a], self->points[b], self->points[c], self->points[d],
                         (float)self->frame / (2.0f * time));
        } else {
            FUN_00251fc4(self, &point, &tangent, self->points[self->part % count], self->points[(self->part + 1) % count],
                         self->points[(self->part + 2) % count], self->points[(self->part + 3) % count],
                         (float)self->frame / (float)(self->frames * 2));
        }
        self->pos = point;
        Mat4 mat;
        if (self->kind == 39)
            FUN_0004d644(&mat, &DAT_002cc260, 1.5707964f);
        else
            mat = FUN_0001d5e4(tangent);
        mat.pos = self->pos;
        if (self->kind == 32) {
            FUN_00055b64(&self->pose, &DAT_002cc260);
            if (self->kind == 32)
                mat.z = mat.z * -1.0f;
            mat.pos = self->pos * UNITS;
            mat.pos.x = -mat.pos.x;
            mat.pos.y = -mat.pos.y;
            Mat4 out;
            out = mat;
            self->pose.SetMat(self->bodyMat, out);
            Mat4 mark = DAT_002cc260;
            mark.pos = self->pos * UNITS;
            mark.pos.x = -mark.pos.x;
            mark.pos.y = 60.0f;
            out = mark;
            self->pose.SetMat(self->markMat, out);
            FUN_00059f10(&self->pose);
        } else {
            FUN_00055b64(&self->pose, &mat);
        }
        self->frame++;
        if (self->mode == 6) {
            if ((float)self->frame >= 2.0f * time) {
                self->frame = 0;
                self->part++;
                self->part %= count;
            }
        } else if (self->frame >= self->frames * 2) {
            self->frame = 0;
            self->part++;
            self->part %= count;
        }
    }
    if (DAT_003e19f0->state != 7 && DAT_003e19f0->replay->running == 0) {
        self->savedFrame = self->frame;
        self->savedPart = self->part;
    }
}
