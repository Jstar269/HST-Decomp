/* HSTMATCH module=EBOOT.BIN start=0x000a938c end=0x000a975c symbol=FUN_000a938c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6, from the draft wip/check_motion_limits_000a938c.cpp); exact match verified; names and types await human review. */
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

static inline float Lim2(Obj *self)
{
    float k = FUN_000b3c68(self)->f184 * 0.01f;
    return (1.0f - k) * -(FUN_000b3c68(self)->f24 * 0.01f);
}

static inline bool Stage23(Obj *self, float y)
{
    bool ok2;
    float lim = -(FUN_000b3c68(self)->f24 * 0.01f);
    if (y > lim && y < 0.0f) ok2 = true;
    else ok2 = false;
    bool ok3;
    if (ok2 && y <= Lim2(self)) ok3 = true;
    else ok3 = false;
    return ok3;
}

static inline float Min(const float &a, const float &b)
{
    return !(a > b) ? a : b;
}

static inline int InBand(Obj *self, float z, float x)
{
    float w2, w1, av, res, v, blend;
    v = z - DAT_0034129c * 0.01f;
    res = 0.0f;
    av = fabsf(v);
    if (av > FUN_001621c0(DAT_00341120, 0) * 0.01f) {
        int sign;
        float w;
        float q;
        if (v < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        w = v - (float)sign * (FUN_001621c0(DAT_00341120, 0) * 0.01f);
        if (w > 0.0f) {
            q = w / (DAT_00341294 * 0.01f * (float)DAT_00341284);
        } else {
            q = w / (DAT_00341294 * 0.01f * (float)DAT_00341288);
        }
        res = Min(q, DAT_002d46ac);
    }
    w1 = FUN_00164474(FUN_000b3c68(self), self->f440) * 0.01f;
    w2 = FUN_0016442c(FUN_000b3c68(self), self->f440) * 0.01f;
    blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b3c68(self)->f2c * 0.01f);
    return fabsf(x) < blend;
}

extern "C" int FUN_000a938c(Obj *self, const Vec4 *a, const Vec4 *b, unsigned char flag)
{
    Vec4 pos;
    Vec4 ball;
    FUN_00022434(&ball, a, b);
    pos = ball;
    if (flag == (self->f150 == 0)) {
        pos.x = max(DAT_002d46a4, pos.x);
    } else {
        pos.x = min(DAT_002d46a8, pos.x);
    }
    float y, x, z;
    x = pos.x;
    y = pos.y;
    z = pos.z;
    bool ok;
    if (fabsf(x) < FUN_000b3c68(self)->f2c * 0.01f && !InBand(self, z, x)) ok = true;
    else ok = false;
    int r;
    if (ok && Stage23(self, y)) r = 1;
    else r = 0;
    return r;
}
