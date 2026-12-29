/* HSTMATCH module=hstp_trans_main.prx start=0x000538d8 end=0x00054098 symbol=FUN_000538d8 lang=c++ */
/* Reconstruction by an AI agent: port of mat4_inverse_00052e18.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): builds the matrix of cofactors in one expression with the constructors, in place of 64 locals; exact match verified; names and types await human review. */
/* Inverse of a 4x4 matrix by cofactors; a constant matrix when the determinant is zero. */
#include "hst/mat4_rows.h"

extern "C" {
extern const Mat4 DAT_002cc260;                         /* identity; all zero in the file */
float FUN_000537c8(const Mat4 *);                       /* determinant */
Vec4 *FUN_000224c0(Vec4 *out, const Vec4 *v, float s);  /* v * s */
}

static inline void Scale(Vec4 &v, float s)
{
    FUN_000224c0(&v, &v, s);
}

/* The matrix of the cofactors, already transposed, divided by the determinant. */
extern "C" Mat4 FUN_000538d8(const Mat4 *m)
{
    float det = FUN_000537c8(m);
    if (det == 0.0f)
        return DAT_002cc260;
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
