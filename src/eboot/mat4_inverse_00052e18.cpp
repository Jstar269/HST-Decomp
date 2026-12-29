/* HSTMATCH module=EBOOT.BIN start=0x00052e18 end=0x000535d8 symbol=FUN_00052e18 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): builds the matrix of cofactors in one expression with the constructors, in place of 64 locals; exact match verified; names and types await human review. */
/* Inverse of a 4x4 matrix by cofactors; a constant matrix when the determinant is zero. */
#include "hst/mat4_rows.h"

extern "C" {
extern const Mat4 DAT_002bc410;                         /* identity; all zero in the file */
float FUN_00052d08(const Mat4 *);                       /* determinant */
Vec4 *FUN_00022498(Vec4 *out, const Vec4 *v, float s);  /* v * s */
}

static inline void Scale(Vec4 &v, float s)
{
    FUN_00022498(&v, &v, s);
}

/* The matrix of the cofactors, already transposed, divided by the determinant. */
extern "C" Mat4 FUN_00052e18(const Mat4 *m)
{
    float det = FUN_00052d08(m);
    if (det == 0.0f)
        return DAT_002bc410;
    Mat4 out(
        Vec4(
            m->r1.y * (m->r2.z * m->r3.w - m->r2.w * m->r3.z) + m->r1.z * (m->r2.w * m->r3.y - m->r2.y * m->r3.w)
                + m->r1.w * (m->r2.y * m->r3.z - m->r2.z * m->r3.y),
            m->r2.y * (m->r0.z * m->r3.w - m->r0.w * m->r3.z) + m->r2.z * (m->r0.w * m->r3.y - m->r0.y * m->r3.w)
                + m->r2.w * (m->r0.y * m->r3.z - m->r0.z * m->r3.y),
            m->r3.y * (m->r0.z * m->r1.w - m->r0.w * m->r1.z) + m->r3.z * (m->r0.w * m->r1.y - m->r0.y * m->r1.w)
                + m->r3.w * (m->r0.y * m->r1.z - m->r0.z * m->r1.y),
            m->r0.y * (m->r1.w * m->r2.z - m->r1.z * m->r2.w) + m->r0.z * (m->r1.y * m->r2.w - m->r1.w * m->r2.y)
                + m->r0.w * (m->r1.z * m->r2.y - m->r1.y * m->r2.z)),
        Vec4(
            m->r1.z * (m->r2.x * m->r3.w - m->r2.w * m->r3.x) + m->r1.w * (m->r2.z * m->r3.x - m->r2.x * m->r3.z)
                + m->r1.x * (m->r2.w * m->r3.z - m->r2.z * m->r3.w),
            m->r2.z * (m->r0.x * m->r3.w - m->r0.w * m->r3.x) + m->r2.w * (m->r0.z * m->r3.x - m->r0.x * m->r3.z)
                + m->r2.x * (m->r0.w * m->r3.z - m->r0.z * m->r3.w),
            m->r3.z * (m->r0.x * m->r1.w - m->r0.w * m->r1.x) + m->r3.w * (m->r0.z * m->r1.x - m->r0.x * m->r1.z)
                + m->r3.x * (m->r0.w * m->r1.z - m->r0.z * m->r1.w),
            m->r0.z * (m->r1.w * m->r2.x - m->r1.x * m->r2.w) + m->r0.w * (m->r1.x * m->r2.z - m->r1.z * m->r2.x)
                + m->r0.x * (m->r1.z * m->r2.w - m->r1.w * m->r2.z)),
        Vec4(
            m->r1.w * (m->r2.x * m->r3.y - m->r2.y * m->r3.x) + m->r1.x * (m->r2.y * m->r3.w - m->r2.w * m->r3.y)
                + m->r1.y * (m->r2.w * m->r3.x - m->r2.x * m->r3.w),
            m->r2.w * (m->r0.x * m->r3.y - m->r0.y * m->r3.x) + m->r2.x * (m->r0.y * m->r3.w - m->r0.w * m->r3.y)
                + m->r2.y * (m->r0.w * m->r3.x - m->r0.x * m->r3.w),
            m->r3.w * (m->r0.x * m->r1.y - m->r0.y * m->r1.x) + m->r3.x * (m->r0.y * m->r1.w - m->r0.w * m->r1.y)
                + m->r3.y * (m->r0.w * m->r1.x - m->r0.x * m->r1.w),
            m->r0.w * (m->r1.y * m->r2.x - m->r1.x * m->r2.y) + m->r0.x * (m->r1.w * m->r2.y - m->r1.y * m->r2.w)
                + m->r0.y * (m->r1.x * m->r2.w - m->r1.w * m->r2.x)),
        Vec4(
            m->r1.x * (m->r2.z * m->r3.y - m->r2.y * m->r3.z) + m->r1.y * (m->r2.x * m->r3.z - m->r2.z * m->r3.x)
                + m->r1.z * (m->r2.y * m->r3.x - m->r2.x * m->r3.y),
            m->r2.x * (m->r0.z * m->r3.y - m->r0.y * m->r3.z) + m->r2.y * (m->r0.x * m->r3.z - m->r0.z * m->r3.x)
                + m->r2.z * (m->r0.y * m->r3.x - m->r0.x * m->r3.y),
            m->r3.x * (m->r0.z * m->r1.y - m->r0.y * m->r1.z) + m->r3.y * (m->r0.x * m->r1.z - m->r0.z * m->r1.x)
                + m->r3.z * (m->r0.y * m->r1.x - m->r0.x * m->r1.y),
            m->r0.x * (m->r1.y * m->r2.z - m->r1.z * m->r2.y) + m->r0.y * (m->r1.z * m->r2.x - m->r1.x * m->r2.z)
                + m->r0.z * (m->r1.x * m->r2.y - m->r1.y * m->r2.x)));
    float scale = 1.0f / det;
    Scale(out.r0, scale);
    Scale(out.r1, scale);
    Scale(out.r2, scale);
    Scale(out.r3, scale);
    return out;
}
