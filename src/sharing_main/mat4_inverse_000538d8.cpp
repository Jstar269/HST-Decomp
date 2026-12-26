/* HSTMATCH module=hstp_trans_main.prx start=0x000538d8 end=0x00054098 symbol=FUN_000538d8 lang=c++ */
/* Reconstruction by an AI agent: port of mat4_inverse_00052e18.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the elements and their 48 products as locals, defined in the order in which the 16 cofactors use them from the last one to the first. */
/* Inverse of a 4x4 matrix by cofactors; the zero matrix when the determinant is zero. */
#include "hst/mat4_rows.h"

extern "C" {
extern const Mat4 DAT_002cc260;                         /* all zero */
float FUN_000537c8(const Mat4 *);                       /* determinant */
Vec4 *FUN_000224c0(Vec4 *out, const Vec4 *v, float s);  /* v * s */
}

static inline void Scale(Vec4 &v, float s)
{
    FUN_000224c0(&v, &v, s);
}

/* mRC is the element in row R and column C, mRC_SD the product of two elements. */
extern "C" Mat4 FUN_000538d8(const Mat4 *m)
{
    float det = FUN_000537c8(m);
    if (det == 0.0f)
        return DAT_002cc260;
    float m22 = m->r[2].z;
    float m10 = m->r[1].x;
    float m10_22 = m10 * m22;
    float m20 = m->r[2].x;
    float m12 = m->r[1].z;
    float m12_20 = m12 * m20;
    float m01 = m->r[0].y;
    float m21 = m->r[2].y;
    float m12_21 = m12 * m21;
    float m11 = m->r[1].y;
    float m11_22 = m11 * m22;
    float m00 = m->r[0].x;
    float m11_20 = m11 * m20;
    float m10_21 = m10 * m21;
    float m02 = m->r[0].z;
    float m02_10 = m02 * m10;
    float m00_12 = m00 * m12;
    float m31 = m->r[3].y;
    float m01_12 = m01 * m12;
    float m02_11 = m02 * m11;
    float m30 = m->r[3].x;
    float m00_11 = m00 * m11;
    float m01_10 = m01 * m10;
    float m32 = m->r[3].z;
    float m02_30 = m02 * m30;
    float m00_32 = m00 * m32;
    float m01_32 = m01 * m32;
    float m02_31 = m02 * m31;
    float m00_31 = m00 * m31;
    float m01_30 = m01 * m30;
    float m22_30 = m22 * m30;
    float m20_32 = m20 * m32;
    float m21_32 = m21 * m32;
    float m22_31 = m22 * m31;
    float m20_31 = m20 * m31;
    float m21_30 = m21 * m30;
    float m23 = m->r[2].w;
    float m11_23 = m11 * m23;
    float m13 = m->r[1].w;
    float m13_21 = m13 * m21;
    float m13_20 = m13 * m20;
    float m10_23 = m10 * m23;
    float m03 = m->r[0].w;
    float m03_11 = m03 * m11;
    float m01_13 = m01 * m13;
    float m00_13 = m00 * m13;
    float m03_10 = m03 * m10;
    float m03_31 = m03 * m31;
    float m33 = m->r[3].w;
    float m01_33 = m01 * m33;
    float m00_33 = m00 * m33;
    float m03_30 = m03 * m30;
    float m23_31 = m23 * m31;
    float m21_33 = m21 * m33;
    float m20_33 = m20 * m33;
    float m23_30 = m23 * m30;
    float m13_22 = m13 * m22;
    float m12_23 = m12 * m23;
    float m02_13 = m02 * m13;
    float m03_12 = m03 * m12;
    float m02_33 = m02 * m33;
    float m03_32 = m03 * m32;
    float m22_33 = m22 * m33;
    float m23_32 = m23 * m32;
    float scale = 1.0f / det;
    Mat4 out;
    out.r[0].x = m11 * (m22_33 - m23_32) + m12 * (m23_31 - m21_33) + m13 * (m21_32 - m22_31);
    out.r[0].y = m21 * (m02_33 - m03_32) + m22 * (m03_31 - m01_33) + m23 * (m01_32 - m02_31);
    out.r[0].z = m31 * (m02_13 - m03_12) + m32 * (m03_11 - m01_13) + m33 * (m01_12 - m02_11);
    out.r[0].w = m01 * (m13_22 - m12_23) + m02 * (m11_23 - m13_21) + m03 * (m12_21 - m11_22);
    out.r[1].x = m12 * (m20_33 - m23_30) + m13 * (m22_30 - m20_32) + m10 * (m23_32 - m22_33);
    out.r[1].y = m22 * (m00_33 - m03_30) + m23 * (m02_30 - m00_32) + m20 * (m03_32 - m02_33);
    out.r[1].z = m32 * (m00_13 - m03_10) + m33 * (m02_10 - m00_12) + m30 * (m03_12 - m02_13);
    out.r[1].w = m02 * (m13_20 - m10_23) + m03 * (m10_22 - m12_20) + m00 * (m12_23 - m13_22);
    out.r[2].x = m13 * (m20_31 - m21_30) + m10 * (m21_33 - m23_31) + m11 * (m23_30 - m20_33);
    out.r[2].y = m23 * (m00_31 - m01_30) + m20 * (m01_33 - m03_31) + m21 * (m03_30 - m00_33);
    out.r[2].z = m33 * (m00_11 - m01_10) + m30 * (m01_13 - m03_11) + m31 * (m03_10 - m00_13);
    out.r[2].w = m03 * (m11_20 - m10_21) + m00 * (m13_21 - m11_23) + m01 * (m10_23 - m13_20);
    out.r[3].x = m10 * (m22_31 - m21_32) + m11 * (m20_32 - m22_30) + m12 * (m21_30 - m20_31);
    out.r[3].y = m20 * (m02_31 - m01_32) + m21 * (m00_32 - m02_30) + m22 * (m01_30 - m00_31);
    out.r[3].z = m30 * (m02_11 - m01_12) + m31 * (m00_12 - m02_10) + m32 * (m01_10 - m00_11);
    out.r[3].w = m00 * (m11_22 - m12_21) + m01 * (m12_20 - m10_22) + m02 * (m10_21 - m11_20);
    Scale(out.r[0], scale);
    Scale(out.r[1], scale);
    Scale(out.r[2], scale);
    Scale(out.r[3], scale);
    return out;
}
