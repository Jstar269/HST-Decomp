/* HSTMATCH module=hstp_trans_main.prx start=0x0001d1e0 end=0x0001d418 symbol=FUN_0001d1e0 lang=c++ */
/* Clone of src/eboot/quat_slerp_0001d594.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lanes fm11 and agy1224s5); exact match verified; names and types await human review. */
/* Spherical interpolation between two quaternions; takes the short way round and returns the end value when they
   are nearly equal. */
#pragma inline_depth(8)
struct Quat {
    float x, y, z, w;
    Quat() {}
} __attribute__((aligned(16)));
struct QuatWords {
    float v[4];
    float Dot(const Quat &o) const { return v[0] * o.x + v[1] * o.y + v[2] * o.z + v[3] * o.w; }
    void Negate() { v[3] = -v[3]; v[2] = -v[2]; v[1] = -v[1]; v[0] = -v[0]; }
} __attribute__((aligned(16)));
extern "C" {
float FUN_0000bf4c(float angle); /* sinf */
float FUN_0000c5d4(float value); /* acosf */
void FUN_00022440(Quat *sum, const Quat *a, const Quat *b);
void FUN_000224c0(Quat *product, float scale, const float *q);
}

static inline Quat Add(const Quat &a, const Quat &b)
{
    Quat sum;
    FUN_00022440(&sum, &a, &b);
    return sum;
}
static inline Quat Scale(float scale, const QuatWords &q)
{
    Quat product;
    FUN_000224c0(&product, scale, q.v);
    return product;
}
static inline Quat Scale(float scale, const Quat &q)
{
    Quat product;
    FUN_000224c0(&product, scale, &q.x);
    return product;
}
static inline Quat Value(const Quat &q) { return q; }
static inline float Abs(float value) { return value < 0.0f ? -value : value; }

extern "C" void FUN_0001d1e0(Quat *out, const QuatWords &from, const Quat &to, float t)
{
    QuatWords near = from;
    float cosine = near.Dot(to);
    if (cosine < 0.0f) {
        near.Negate();
        cosine = -cosine;
    }
    if (Abs(cosine) >= 1.0f) {
        *out = Value(to);
        return;
    }
    float angle = FUN_0000c5d4(cosine);
    float sine = FUN_0000bf4c(angle);
    if (sine == 0.0f) {
        *out = Value(to);
        return;
    }
    float k0 = FUN_0000bf4c(angle * (1.0f - t)) / sine;
    float k1 = FUN_0000bf4c(angle * t) / sine;
    *out = Add(Scale(k0, near), Scale(k1, to));
}
