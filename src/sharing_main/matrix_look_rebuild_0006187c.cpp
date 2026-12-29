/* HSTMATCH module=hstp_trans_main.prx start=0x0006187c end=0x00061a3c symbol=FUN_0006187c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (generated sh2 candidate unused); corrected by an AI agent (Claude Code, claude-opus-5-6): written in C++ with the vector and matrix operations of its neighbour rotate_basis_up; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));
struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct LookObject {
    void *vptr;
    char pad04[0xc];
    Mat4 matrix;                        /* 0x10 */
    float distance;                     /* 0x50 to the point it looks at */
    char pad54[0xc];
    Vec4 target;                        /* 0x60 */
    float roll;                         /* 0x70 */
};

extern "C" {
Vec4 *FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_00022500(const Vec4 *a, const Vec4 *b);
Vec4 *FUN_00022520(Vec4 *out, const Vec4 *a, const Vec4 *b);
Vec4 *FUN_00022540(Vec4 *out, const Vec4 *v);
float FUN_00022e6c(float);
Vec4 FUN_00061a3c(const Vec4 *dir, float angle);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}
/* Writes one axis of a matrix. */
static inline void SetAxis(Vec4 &row, const Vec4 &v)
{
    row.x = v.x;
    row.y = v.y;
    row.z = v.z;
    row.w = 0.0f;
}
static inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }

/* Makes the rows of a matrix perpendicular and of length one: row 2 keeps its direction, row 1 is only the rough
   up direction, row 3 is copied. */
static inline void Orthonormalize(Mat4 *out, Mat4 *in)
{
    FUN_00022540(&out->r2, &in->r2);
    out->r2.w = 0.0f;
    FUN_00022520(&out->r0, &in->r1, &out->r2);
    FUN_00022540(&out->r0, &out->r0);
    out->r0.w = 0.0f;
    FUN_00022520(&out->r1, &out->r2, &out->r0);
    out->r3 = in->r3;
}

/* Turns the object towards its target, with the roll about that direction, and measures the distance. */
extern "C" void FUN_0006187c(LookObject *self)
{
    Mat4 m;
    SetAxis(m.r2, self->target - self->matrix.r3);
    SetAxis(m.r1, FUN_00061a3c(&m.r2, self->roll));
    Orthonormalize(&m, &m);
    m.r3.x = self->matrix.r3.x;
    m.r3.y = self->matrix.r3.y;
    m.r3.z = self->matrix.r3.z;
    m.r3.w = 1.0f;
    self->matrix = m;
    self->distance = Length(self->target - self->matrix.r3);
}
