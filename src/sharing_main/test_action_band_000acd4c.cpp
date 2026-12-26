/* HSTMATCH module=hstp_trans_main.prx start=0x000acd4c end=0x000ad1f4 symbol=FUN_000acd4c lang=c++ */
/* Clone of src/eboot/test_action_band_000aa358.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
#pragma inline_depth(8)
struct Unit { char pad[340]; void *target; char gap[744]; int level; };
struct Limits { char pad[44]; float f2c; };
extern "C" {
extern float DAT_0037acb4, DAT_003ea5d4, DAT_003ea5dc;
extern int DAT_003ea5c4, DAT_003ea5c8;
extern char DAT_003ea460[];
float FUN_0016e74c(char *, int);
Limits *FUN_000b6e80(Unit *);
float FUN_001709e8(void *, int);
float FUN_001709a0(void *, int);
float FUN_00170a30(void *, int, void *);
float fabsf(float);
}

inline float Min(const float &a, const float &b) { return !(a > b) ? a : b; }

inline bool Inner(Unit *p, Vec4 *pt)
{
    float v, av, res, w2, w1, blend;
    v = pt->z - DAT_003ea5dc * 0.01f;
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
    w1 = FUN_001709e8(FUN_000b6e80(p), p->level) * 0.01f;
    w2 = FUN_001709a0(FUN_000b6e80(p), p->level) * 0.01f;
    blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b6e80(p)->f2c * 0.01f);
    if (fabsf(pt->x) < blend) return true;
    return false;
}

inline bool Outer(Unit *p, Vec4 *pt)
{
    if (fabsf(pt->x) < FUN_000b6e80(p)->f2c * 0.01f && !Inner(p, pt))
        return true;
    return false;
}

extern "C" int FUN_000acd4c(Unit *p, Vec4 *v, int a, unsigned char side)
{
    if (!Inner(p, v) && !Outer(p, v)) {
        float limit = FUN_00170a30(FUN_000b6e80(p), p->level, p->target) * 0.01f;
        if (a) {
            if (!side) limit *= 2.0f / 3.0f;
        } else limit *= 1.5f;
        if (fabsf(v->x) < limit) return 1;
    }
    return 0;
}
