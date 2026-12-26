/* HSTMATCH module=hstp_trans_main.prx start=0x000ac984 end=0x000acd4c symbol=FUN_000ac984 lang=c++ */
/* Reconstruction by an AI agent: port of blend_height_check_000a9f90.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Same blend-factor arithmetic as src/sharing_main/blend_factor_000aacac.cpp but expanded flat (an inline copy of it gave the wrong FP callee-saved numbering). Locals declared in the order v, y, x ... w2, w1 (earlier-declared float = higher callee-saved register), the comparison stored in a bool before the branch, max/min const-reference helpers as in check_motion_limits_000ac53c.cpp. */
struct Limits {
    char pad00[0x2c];
    float reach;            /* 0x2c, percent */
    char pad30[0x3c - 0x30];
    float height;           /* 0x3c, percent */
};

extern "C" {
extern const float DAT_0037acac;
extern const float DAT_0037acb0;
extern float DAT_0037acb4;
extern char DAT_003ea460[];
extern int DAT_003ea5c4;
extern int DAT_003ea5c8;
extern float DAT_003ea5d4;
extern float DAT_003ea5dc;
extern void FUN_0002245c(void *dst, int, int);
extern Limits *FUN_000b6e80(void *obj);
extern float FUN_0016e74c(char *, int);
extern float FUN_001709a0(Limits *, int);
extern float FUN_001709e8(Limits *, int);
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

static inline float Min(const float &a, const float &b)
{
  return !(a > b) ? a : b;
}

struct Vec4 {
    float x, y, z, w;
};

struct Obj {
    char pad00[0x150];
    int f150;
    char pad154[0x440 - 0x154];
    int f440;
};

enum { kBand = 60 };       /* height of the band above which a banded test fails, in centimetres */

/* True when `y` lies below the lower limit, or below zero if `strict` is not set; a `banded` test also wants it near the limit. */

/* Lower limit of the height, in metres. */
static inline float Lower(Obj *obj) { return -(FUN_000b6e80(obj)->height * 0.01f); }
static inline bool Below(Obj *obj, float y, bool strict) { return (!strict && 0.0f > y) || Lower(obj) >= y; }
static inline bool Near(Obj *obj, float y, bool banded) { return !banded || y > Lower(obj) - kBand * 0.01f; }
static inline bool CheckHeight(Obj *obj, float y, bool banded, bool strict)
{
    return Below(obj, y, strict) && Near(obj, y, banded);
}


extern "C" int FUN_000ac984(Obj *param_1, int param_2, int param_3, unsigned char param_4, int param_5, int param_6) {
    Vec4 local_10;
    Vec4 local_20;
    float v;
    float y;
    float x;
    float res;
    float av;
    float w2;
    float w1;
    float blend;
    bool cond1;

    FUN_0002245c(&local_20, param_2, param_3);
    local_10 = local_20;

    if (param_4 == (param_1->f150 == 0)) {
        local_10.x = max(DAT_0037acac, local_10.x);
    } else {
        local_10.x = min(DAT_0037acb0, local_10.x);
    }

    x = local_10.x;
    y = local_10.y;
    v = local_10.z - DAT_003ea5dc * 0.01f;
    res = 0.0f;
    av = fabsf(v);
    if (av > FUN_0016e74c(DAT_003ea460, 0) * 0.01f) {
        int sign;
        float w;
        float q;
        if (v < 0.0f) {
            sign = -1;
        } else {
            sign = 1;
        }
        w = v - (float)sign * (FUN_0016e74c(DAT_003ea460, 0) * 0.01f);
        if (w > 0.0f) {
            q = w / (DAT_003ea5d4 * 0.01f * (float)DAT_003ea5c4);
        } else {
            q = w / (DAT_003ea5d4 * 0.01f * (float)DAT_003ea5c8);
        }
        res = Min(q, DAT_0037acb4);
    }
    w1 = FUN_001709e8(FUN_000b6e80(param_1), param_1->f440) * 0.01f;
    w2 = FUN_001709a0(FUN_000b6e80(param_1), param_1->f440) * 0.01f;
    blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b6e80(param_1)->reach * 0.01f);
    cond1 = fabsf(x) < blend;
    if (cond1) {
        if (CheckHeight(param_1, y, param_5, param_6))
            return 1;
    }
    return 0;
}
