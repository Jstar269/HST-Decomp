/* HSTMATCH module=EBOOT.BIN start=0x000a902c end=0x000a938c symbol=FUN_000a902c lang=c++ */
/* Reconstruction adapted from wip/check_motion_limits_000a938c.cpp; NEAR MISS, not exact: 216 of 216 words, 19 differing; names and types await human review. */
struct Vec4;
extern "C" {
extern const float DAT_002d46a4;
extern const float DAT_002d46a8;
extern const float DAT_002d46ac;
extern float DAT_0034129c;
extern float DAT_00341294;
extern int DAT_00341284;
extern int DAT_00341288;
extern char DAT_00341120[];
extern void FUN_00022434(Vec4 *dst, const Vec4 *a, const Vec4 *b);
extern float FUN_001621c0(void *, int);
extern float FUN_00164474(void *, int);
extern float FUN_0016442c(void *, int);
extern float fabsf(float);
}

template <typename T>
static inline const T &max(const T &a, const T &b) {
    return (a < b) ? b : a;
}

template <typename T>
static inline const T &min(const T &a, const T &b) {
    return (b < a) ? b : a;
}

struct Vec4 {
    float x, y, z, w;
};

struct Ctx {
    char pad0[0x24];
    float f24;
    char pad28[4];
    float f2c;
    char pad30[0x184 - 0x30];
    float f184;
};

struct Obj {
    char pad[0x150];
    int f150;
    char pad154[0x440 - 0x154];
    int f440;
};

extern "C" Ctx *FUN_000b3c68(Obj *);

static inline bool check_range(float y, float lim)
{
    if (y > lim && y < 0.0f) return true;
    return false;
}

static inline int InBand(Obj *self, float z, float x)
{
    z = z - DAT_0034129c * 0.01f;
    float t = 0.0f;
    float az = fabsf(z);
    if (az > FUN_001621c0(DAT_00341120, 0) * 0.01f) {
        int sg = z < 0.0f ? -1 : 1;
        float e = FUN_001621c0(DAT_00341120, 0);
        float z2 = z - (float)sg * (e * 0.01f);
        float q;
        if (z2 > 0.0f) q = z2 / (DAT_00341294 * 0.01f * (float)DAT_00341284);
        else q = z2 / (DAT_00341294 * 0.01f * (float)DAT_00341288);
        t = (q > DAT_002d46ac) ? DAT_002d46ac : q;
    }
    float h0, h1;
    h1 = FUN_00164474(FUN_000b3c68(self), self->f440) * 0.01f;
    h0 = FUN_0016442c(FUN_000b3c68(self), self->f440) * 0.01f;
    Ctx *c = FUN_000b3c68(self);
    float thr = (1.0f - (h0 + t * (h1 - h0))) * (c->f2c * 0.01f);
    return fabsf(x) < thr;
}

extern "C" int FUN_000a902c(Obj *self, const Vec4 *a, const Vec4 *b, unsigned char flag)
{
    Vec4 local_10;
    Vec4 local_20;
    FUN_00022434(&local_20, a, b);
    local_10 = local_20;
    if (flag == (self->f150 == 0)) {
        local_10.x = max(DAT_002d46a4, local_10.x);
    } else {
        local_10.x = min(DAT_002d46a8, local_10.x);
    }
    float x, y, z;
    x = local_10.x;
    y = local_10.y;
    z = local_10.z;
    bool ok;
    if (fabsf(x) < FUN_000b3c68(self)->f2c * 0.01f && !InBand(self, z, x)) ok = true;
    else ok = false;
    int r;
    if (ok && check_range(y, -(FUN_000b3c68(self)->f24 * 0.01f))) r = 1;
    else r = 0;
    return r;
}
// NEAR 19: x and z FPR colours are reversed and the threshold expression's schedule differs.
// The adjacent 0x000a938c reconstruction supplies the same band helper and clamped-vector structure.
// Ruled out: reversing the helper's scalar arguments, a separate delta, moving the first
// range test into the band helper, direct vector-field use, and a by-value vector argument.
// Its sibling also ruled out reference x, member InBand, and local declaration permutations.
// near miss from lane terraflex-20261205 (unreviewed)
