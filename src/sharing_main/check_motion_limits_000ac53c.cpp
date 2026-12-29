/* HSTMATCH module=hstp_trans_main.prx start=0x000ac53c end=0x000ac714 symbol=FUN_000ac53c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type scene ball velocity and character reach data; exact match verified; names and types await human review. */

#include "hst/scene.h"
#include "hst/ball.h"

struct MotionStats {
    char pad00[0x24];
    float standReach;
    char pad28[4];
    float sideReach;
    char pad30[0x1c4 - 0x30];
    float unk1c4;
};

extern "C" {
extern Scene *DAT_003e19f0;
extern const float DAT_0037acac;
extern const float DAT_0037acb0;

extern void FUN_0002245c(void *dst, const void *, const void *);
extern MotionStats *FUN_000b6e80(void *obj);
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

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

struct Obj {
    char pad[0x150];
    int f_150;
};

static inline bool check_range(float y, float lim2) {
    if (y > lim2 && y < 0.0f) {
        return true;
    }
    return false;
}

extern "C" int FUN_000ac53c(Obj *param_1, const Vec4 *param_2, const Vec4 *param_3, unsigned char param_4, int param_5) {
    if (param_5 == 1) {
        Ball *ball = DAT_003e19f0->ball;
        float val = ball->vel.y;
        if (val < 0.0f) {
            Vec4 local_10;
            Vec4 local_20;
            FUN_0002245c(&local_20, param_2, param_3);

            local_10 = local_20;

            if (param_4 == (param_1->f_150 == 0)) {
                local_10.x = max(DAT_0037acac, local_10.x);
            } else {
                local_10.x = min(DAT_0037acb0, local_10.x);
            }

            float x = local_10.x;
            float y = local_10.y;

            MotionStats *sub1 = FUN_000b6e80(param_1);
            float limit1 = sub1->sideReach * 0.01f;
            bool cond1 = fabsf(x) < limit1;
            if (cond1) {
                MotionStats *sub2 = FUN_000b6e80(param_1);
                float neg = -(sub2->standReach * 0.01f);
                MotionStats *sub3 = FUN_000b6e80(param_1);
                float lim2 = neg * sub3->unk1c4 * 0.01f;
                if (check_range(y, lim2)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
