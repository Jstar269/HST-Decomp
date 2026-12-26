/* HSTMATCH module=EBOOT.BIN start=0x0027c328 end=0x0027c750 symbol=FUN_0027c328 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; matching idioms: `#pragma inline_depth(8)` (without it the vector built inside the target sum is an out-of-line call), the distance is stored in a local that nothing reads; names and types await human review. */
#pragma inline_depth(8)
#include "hst/blend_obj.h"
#include "hst/entry_pool.h"
#include "hst/prize_camera.h"

typedef PrizeVec4 Vec4;

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

/* Point kinds with a meaning of their own here. */
enum { POINT_PAIR_A = 1, POINT_PAIR_B = 2, POINT_OPPONENT = 3, POINT_ALONG_HEADING = 14 };

#define DEG_TO_RAD 0.017453292f
#define RAD_TO_DEG 57.29578f

extern "C" {
extern const Mat4 DAT_002bc410;
Vec4 FUN_0027c750(BlendObj *, int, int);
float FUN_00169f08(const Vec4 *, const Vec4 *);
void FUN_0004d2cc(Mat4 *, const Mat4 *, float);
void FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void FUN_000609f8(PrizeCamera *);
}

inline void Set(Vec4 &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

inline Vec4 MakeVec(float x, float y, float z, float w)
{
    Vec4 r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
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

inline float Length(const Vec4 &v)
{
    return FUN_00022e44(FUN_000224d8(&v, &v));
}

/* Sets camera `slot` from a table entry: places it around the entry's point, turned by the entry's yaw (mirrored on
   the far side of the court), aims it above the point and copies the field of view. */
extern "C" void FUN_0027c328(BlendObj *self, int slot, PoolEntry *key)
{
    self->keys[slot] = key;
    Vec4 from;
    Set(from, 0.0f, 0.0f, 0.0f, 1.0f);
    Vec4 to;
    Set(to, 0.0f, 0.0f, 0.0f, 1.0f);
    from = FUN_0027c750(self, key->point_kind, self->pointIndex);
    to = FUN_0027c750(self, key->point_kind, self->pointIndex);
    float yaw;
    if (key->point_kind == POINT_PAIR_A || key->point_kind == POINT_PAIR_B) {
        if (FUN_0027c750(self, POINT_OPPONENT, -1).z > 0.0f)
            yaw = 180.0f + key->yaw_deg;
        else
            yaw = key->yaw_deg;
    } else {
        if (from.z > 0.0f)
            yaw = 180.0f + key->yaw_deg;
        else
            yaw = key->yaw_deg;
    }
    if (key->point_kind == POINT_ALONG_HEADING)
        yaw = key->yaw_deg + RAD_TO_DEG * FUN_00169f08(&from, &to);
    Vec4 offset;
    Mat4 rot = DAT_002bc410;
    Set(rot.r3, 0.0f, -key->height, key->distance, 1.0f);
    FUN_0004d2cc(&rot, &rot, DEG_TO_RAD * yaw);
    offset = rot.r3;
    Vec4 shift;
    Set(shift, key->shift_x, 0.0f, key->shift_z, 0.0f);
    self->cams[slot]->eye = from + offset + shift;
    self->cams[slot]->target = to + MakeVec(0.0f, -key->target_height, 0.0f, 0.0f) + shift;
    FUN_000609f8(self->cams[slot]);
    float fov = key->fov;
    if (self->tableIndex == 0 && self->elapsed > 0.0f && self->elapsed < self->duration) {
        float dist = Length(from - to);
    }
    self->cams[slot]->fov_x = fov;
}
