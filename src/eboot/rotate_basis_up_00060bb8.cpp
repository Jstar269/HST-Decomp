/* HSTMATCH module=EBOOT.BIN start=0x00060bb8 end=0x00060e2c symbol=FUN_00060bb8 lang=c++ */
/* Clone of src/sharing_main/rotate_basis_up_00061a3c.cpp (hstclone.py tag c145620): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): wrote the clean-up of the matrix rows as one helper that copies row 3 from its source; exact match verified; names and types await human review. */
/* Builds a basis from dir (up is Y, or Z when dir is nearly parallel to Y), turns it by the angle about dir and
   returns row 1. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));
struct Mat4 {
    Vec4 r0, r1, r2, r3;
};
struct Quat {
    float x, y, z, w;
    Quat() {}
    Quat(const Quat &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

extern "C" {
float fabsf(float);
extern Mat4 DAT_002bc410;
extern Vec4 DAT_002bc420;
extern Vec4 DAT_002bc430;
Vec4 *FUN_00022518(Vec4 *out, const Vec4 *v);
Vec4 *FUN_000224f8(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
Mat4 *FUN_00022570(Mat4 *out, const Mat4 *a, const Mat4 *b);
Quat FUN_0001d0b8(const Vec4 *axis, float angle);
Mat4 FUN_0001d164(const Quat *q);
}

inline float Dot(const Vec4 &a, const Vec4 &b)
{
    return FUN_000224d8(&a, &b);
}

inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

/* Makes the rows of a matrix perpendicular and of length one: row 2 keeps its direction, row 1 is only the rough
   up direction, row 3 is copied. */
static inline void Orthonormalize(Mat4 *out, const Mat4 *in)
{
    FUN_00022518(&out->r2, &in->r2);
    out->r2.w = 0.0f;
    FUN_000224f8(&out->r0, &in->r1, &out->r2);
    FUN_00022518(&out->r0, &out->r0);
    out->r0.w = 0.0f;
    FUN_000224f8(&out->r1, &out->r2, &out->r0);
    out->r3 = in->r3;
}

extern "C" Vec4 FUN_00060bb8(const Vec4 *dir, float angle)
{
    Mat4 m;
    m = DAT_002bc410;
    m.r2 = *dir;
    if (fabsf(Dot(Normalize(m.r2), DAT_002bc420)) <= 0.99999988f)
        m.r1 = DAT_002bc420;
    else
        m.r1 = DAT_002bc430;
    Orthonormalize(&m, &m);
    Quat q = FUN_0001d0b8(&m.r2, angle);
    Mat4 rot = FUN_0001d164(&q);
    FUN_00022570(&m, &rot, &m);
    return m.r1;
}
