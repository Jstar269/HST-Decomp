/* HSTMATCH module=hstp_trans_main.prx start=0x00061f00 end=0x00062054 symbol=FUN_00061f00 lang=c++ */
/* Reconstruction by an AI agent: port of quad_turn_0006107c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

/* The point `length` along `axis` from `start`. */
inline Vec4 Along(const Vec4 &start, const Vec4 &axis, float length)
{
    Vec4 d = axis * length;
    return start + d;
}

struct Pivot {
    char pad00[0x30];
    Vec4 axis;          /* 0x30 */
    Vec4 pos;           /* 0x40 */
    float length;       /* 0x50 */

    Vec4 End() const { return Along(pos, axis, length); }
};

extern "C" {
void FUN_0001cd04(Vec4 *quat, const Vec4 *axis, float angle);
void FUN_0001cdb0(Mat4 *m, const Vec4 *quat);
}

inline void Set(Vec4 &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

inline Vec4 operator-(const Vec4 &v)
{
    Vec4 r;
    Set(r, -v.x, -v.y, -v.z, -v.w);
    return r;
}

/* Turns the object about the far end of its arm. */
extern "C" void FUN_00061f00(Pivot *self, const Vec4 *axis, float angle)
{
    Vec4 arm = -self->axis * self->length;
    Vec4 quat;
    FUN_0001cd04(&quat, axis, angle);
    Mat4 m;
    FUN_0001cdb0(&m, &quat);
    Vec4Transform(&arm, &m, &arm);
    Vec4 end;
    end = self->End();
    self->pos = end + arm;
}
