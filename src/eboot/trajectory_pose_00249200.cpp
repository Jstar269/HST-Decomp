/* HSTMATCH module=EBOOT.BIN start=0x00249200 end=0x0024973c symbol=FUN_00249200 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (vector helpers as in camera_transform_00243928.cpp); exact match verified; names and types await human review. */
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
extern Pose *DAT_0034a748;
extern int DAT_0034a754;                /* bone that follows the position */
extern int DAT_0034a758;                /* bone of the mirrored copy */
extern const Mat4 DAT_002bc410;         /* unit matrix */
Mat4 FUN_0001d998(const Vec4 *);
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022450(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022498(Vec4 *, const Vec4 *, float);
void FUN_00055044(Pose *, const Mat4 *);
void FUN_00059174(Pose *);
void FUN_0005f0d8(Pose *);
void FUN_0005922c(Pose *);
}

static inline void Step(Pose *pose)
{
    FUN_00059174(pose);
    FUN_0005f0d8(pose);
}

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022418(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float s)
{
    Vec4 r;
    FUN_00022498(&r, &a, s);
    return r;
}

static inline void Scale(Vec4 &v, const Vec4 &s)
{
    FUN_00022450(&v, &v, &s);
}

/* Moves on by the velocity and poses the two bones of the model that follow the position. */
extern "C" void FUN_00249200(Flight *self)
{
    Step(DAT_0034a748);
    self->position = self->position + self->velocity * 0.6f;
    FUN_00055044(DAT_0034a748, &DAT_002bc410);
    Mat4 out;
    Mat4 mat;
    mat = FUN_0001d998(&self->velocity);
    mat.pos = self->position * 100.0f;
    Scale(mat.x, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
    Scale(mat.y, Vec4(1.0f, 1.0f, -1.0f, 1.0f));
    Scale(mat.z, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
    Scale(mat.pos, Vec4(-1.0f, -1.0f, 1.0f, 1.0f));
    out = mat;
    DAT_0034a748->SetMat(DAT_0034a754, out);
    Mat4 mark = DAT_002bc410;
    mark.pos = self->position * 100.0f;
    mark.pos.x = -mark.pos.x;
    mark.pos.y = 10.0f;
    out = mark;
    DAT_0034a748->SetMat(DAT_0034a758, out);
    FUN_0005922c(DAT_0034a748);
    self->frame++;
}
