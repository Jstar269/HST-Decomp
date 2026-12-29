/* HSTMATCH module=hstp_trans_main.prx start=0x000ab274 end=0x000ab60c symbol=FUN_000ab274 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): read both range factors through the player parameter getter; exact match verified; names and types await human review. */
#include "hst/chara_player.h"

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
extern int FUN_000ab7d4(void *, int, int, unsigned char);
extern int FUN_000ad4d8(void *, int, int, unsigned char, int, int, int);
extern PlayerRangeParam *FUN_000b6e80(CharaPlayer *obj);
extern float FUN_0016e74c(char *, int);
extern float FUN_001709a0(void *, int);
extern float FUN_001709e8(void *, int);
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

static inline bool check_range(float y, float lim2) {
    if (y > lim2 && y < 0.0f) {
        return true;
    }
    return false;
}

struct Vec4 {
    float x, y, z, w;
};


extern "C" int FUN_000ab274(CharaPlayer *param_1, int param_2, int param_3, unsigned char param_4, int param_5) {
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

    if (param_4 == (param_1->unk150 == 0)) {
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
    w1 = FUN_001709e8(FUN_000b6e80(param_1), param_1->unk440) * 0.01f;
    w2 = FUN_001709a0(FUN_000b6e80(param_1), param_1->unk440) * 0.01f;
    blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b6e80(param_1)->range2c * 0.01f);
    cond1 = fabsf(x) < blend;
    if (cond1) {
        float neg = -(FUN_000b6e80(param_1)->range24 * 0.01f);
        if (check_range(y, neg) && FUN_000ab7d4(param_1, param_2, param_3, param_4) == 0 &&
            FUN_000ad4d8(param_1, param_2, param_3, param_4, param_5, 1, 0) == 0) {
            return 1;
        }
    }
    return 0;
}
