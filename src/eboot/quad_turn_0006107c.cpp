/* HSTMATCH module=EBOOT.BIN start=0x0006107c end=0x000611d0 symbol=FUN_0006107c lang=c++ */
/* Reconstruction by an AI agent from the disassembly, object layout from quad_chain_copy_000611d0.cpp; exact match verified; names and types await human review. */
#pragma inline_depth(8)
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
void FUN_0001d0b8(Vec4 *quat, const Vec4 *axis, float angle);
void FUN_0001d164(Mat4 *m, const Vec4 *quat);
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
extern "C" void FUN_0006107c(Pivot *self, const Vec4 *axis, float angle)
{
    Vec4 arm = -self->axis * self->length;
    Vec4 quat;
    FUN_0001d0b8(&quat, axis, angle);
    Mat4 m;
    FUN_0001d164(&m, &quat);
    Vec4Transform(&arm, &m, &arm);
    Vec4 end;
    end = self->End();
    self->pos = end + arm;
}
