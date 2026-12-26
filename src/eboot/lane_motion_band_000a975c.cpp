/* HSTMATCH module=EBOOT.BIN start=0x000a975c end=0x000a9b48 symbol=FUN_000a975c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s14, Claude Opus 5.6, from the draft wip/lane_motion_band_000a975c.cpp); exact match verified; names and types await human review. */
extern "C" {
extern const float DAT_002d46a4;
extern const float DAT_002d46a8;
extern float DAT_002d46ac;
extern char DAT_00341120[];
extern int DAT_00341284;
extern int DAT_00341288;
extern float DAT_00341294;
extern float DAT_0034129c;
extern void FUN_00022434(void *dst, int, int);
extern float FUN_001621c0(char *, int);
extern float FUN_00164474(void *, int);
extern float FUN_0016442c(void *, int);
extern float fabsf(float);
}
struct Ctx {
    char pad00[0x24];
    float f24;
    char pad28[4];
    float f2c;
    char pad30[0x1ac - 0x30];
    float f1ac;
};
struct Obj {
    char pad00[0x150];
    int f150;
    char pad154[0x440 - 0x154];
    int f440;
};
extern "C" Ctx *FUN_000b3c68(void *obj);

template <typename T>
static inline const T &max(const T &a, const T &b) {
    return (a < b) ? b : a;
}

template <typename T>
static inline const T &min(const T &a, const T &b) {
    return (b < a) ? b : a;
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

static inline bool YBand_000a975c(Obj *obj, float y)
{
    int inband;
    if (y > -(FUN_000b3c68(obj)->f24 * 0.01f) && y < 0.0f)
        inband = 1;
    else
        inband = 0;
    float t;
    bool r;
    if (inband == 0 &&
        (t = FUN_000b3c68(obj)->f1ac * 0.01f,
         y > (t + 1.0f) * -(FUN_000b3c68(obj)->f24 * 0.01f)) && y < 0.0f)
        r = true;
    else
        r = false;
    return r;
}

struct Vec4 {
    float x, y, z, w;
};

extern "C" int FUN_000a975c(Obj *self, int a, int b, unsigned char flag, int kind)
{
    if (kind == 1) {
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
        if (ok && YBand_000a975c(self, y)) return 1;
    }
    return 0;
}
