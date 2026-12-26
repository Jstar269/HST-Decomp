/* HSTMATCH module=hstp_trans_main.prx start=0x00259408 end=0x00259944 symbol=FUN_00259408 lang=c++ */
/* Reconstruction by an AI agent: port of trajectory_pose_00249200.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/path_walker.h"

/* Something that flies off with a steady speed. */
struct Flight {
    char pad000[0x490];
    Vec4 velocity;                      /* 0x490 */
    Vec4 position;                      /* 0x4a0 */
    char pad4b0[4];
    int frame;                          /* 0x4b4 */
};

extern "C" {
extern Pose *DAT_003f3a78;
extern int DAT_003f3a84;                /* bone that follows the position */
extern int DAT_003f3a88;                /* bone of the mirrored copy */
extern const Mat4 DAT_002cc260;         /* unit matrix */
Mat4 FUN_0001d5e4(const Vec4 *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00055b64(Pose *, const Mat4 *);
void FUN_00059e58(Pose *);
void FUN_0005fec8(Pose *);
void FUN_00059f10(Pose *);
}

static inline void Step(Pose *pose)
{
    FUN_00059e58(pose);
    FUN_0005fec8(pose);
}

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022440(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &a, s);
    return r;
}

static inline void Scale(Vec4 &v, const Vec4 &s)
{
    FUN_00022478(&v, &v, &s);
}

/* Moves on by the velocity and poses the two bones of the model that follow the position. */
extern "C" void FUN_00259408(Flight *self)
{
    Step(DAT_003f3a78);
    self->position = self->position + self->velocity * 0.6f;
    FUN_00055b64(DAT_003f3a78, &DAT_002cc260);
    Mat4 out;
    Mat4 mat;
    mat = FUN_0001d5e4(&self->velocity);
    mat.pos = self->position * 100.0f;
    Scale(mat.x, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
    Scale(mat.y, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
    Scale(mat.z, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
    Scale(mat.pos, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
    out = mat;
    DAT_003f3a78->SetMat(DAT_003f3a84, out);
    Mat4 mark = DAT_002cc260;
    mark.pos = self->position * 100.0f;
    mark.pos.x = -mark.pos.x;
    mark.pos.y = 10.0f;
    out = mark;
    DAT_003f3a78->SetMat(DAT_003f3a88, out);
    FUN_00059f10(DAT_003f3a78);
    self->frame++;
}
