/* HSTMATCH module=hstp_trans_main.prx start=0x0001cdb0 end=0x0001cff8 symbol=FUN_0001cdb0 lang=c++ */
/* Clone of src/eboot/matrix_from_quat_0001d164.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11 and agy1224s5); exact match verified; names and types await human review. */
/* Rotation matrix of a quaternion of any length; the rows are made orthonormal again afterwards. */
#pragma inline_depth(8)
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));
struct Matrix {
    Vec4 r0, r1, r2, r3;
};
extern "C" {
Vec4 *FUN_00022520(Vec4 *out, const Vec4 *a, const Vec4 *b); /* cross product */
Vec4 *FUN_00022540(Vec4 *out, const Vec4 *v); /* normalise */
}
static inline Vec4 Cross(const Vec4 &a, const Vec4 &b)
{
    Vec4 product;
    FUN_00022520(&product, &a, &b);
    return product;
}
static inline Vec4 Normalise(const Vec4 &v)
{
    Vec4 unit;
    FUN_00022540(&unit, &v);
    unit.w = 0.0f;
    return unit;
}

extern "C" Matrix FUN_0001cdb0(const Vec4 &q)
{
    float length = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    float scale = length > 0.0f ? 2.0f / length : 0.0f;
    float sx = q.x * scale;
    float sy = q.y * scale;
    float sz = q.z * scale;
    float wx = q.w * sx;
    float wy = q.w * sy;
    float wz = q.w * sz;
    float xx = q.x * sx;
    float xy = q.x * sy;
    float xz = q.x * sz;
    float yy = q.y * sy;
    float yz = q.y * sz;
    float zz = q.z * sz;
    Matrix m;
    m.r0.x = 1.0f - (yy + zz);
    m.r0.y = xy - wz;
    m.r0.z = xz + wy;
    m.r1.x = xy + wz;
    m.r1.y = 1.0f - (xx + zz);
    m.r1.z = yz - wx;
    m.r2.x = xz - wy;
    m.r2.y = yz + wx;
    m.r2.z = 1.0f - (xx + yy);
    m.r0.w = m.r1.w = m.r2.w = 0.0f;
    m.r3.x = m.r3.y = m.r3.z = 0.0f;
    m.r3.w = 1.0f;
    m.r0 = Normalise(m.r0);
    m.r2 = Normalise(Cross(m.r0, m.r1));
    m.r1 = Cross(m.r2, m.r0);
    return m;
}
