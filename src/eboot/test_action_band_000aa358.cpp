/* HSTMATCH module=EBOOT.BIN start=0x000aa358 end=0x000aa800 symbol=FUN_000aa358 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/menu_state.h"
#pragma inline_depth(8)
struct Unit { char pad[340]; void *target; char gap[744]; int level; };
struct Limits { char pad[44]; float f2c; };
extern "C" {
extern float DAT_002d46ac, DAT_00341294, DAT_0034129c;
extern int DAT_00341284, DAT_00341288;
extern char DAT_00341120[];
float FUN_001621c0(char *, int);
Limits *FUN_000b3c68(Unit *);
float FUN_00164474(void *, int);
float FUN_0016442c(void *, int);
float FUN_001644bc(void *, int, void *);
float fabsf(float);
}

inline float Min(const float &a, const float &b) { return !(a > b) ? a : b; }

inline bool Inner(Unit *p, Vec4 *pt)
{
    float v, av, res, w2, w1, blend;
    v = pt->z - DAT_0034129c * 0.01f;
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
    w1 = FUN_00164474(FUN_000b3c68(p), p->level) * 0.01f;
    w2 = FUN_0016442c(FUN_000b3c68(p), p->level) * 0.01f;
    blend = (1.0f - (w2 + res * (w1 - w2))) * (FUN_000b3c68(p)->f2c * 0.01f);
    if (fabsf(pt->x) < blend) return true;
    return false;
}

inline bool Outer(Unit *p, Vec4 *pt)
{
    if (fabsf(pt->x) < FUN_000b3c68(p)->f2c * 0.01f && !Inner(p, pt))
        return true;
    return false;
}

extern "C" int FUN_000aa358(Unit *p, Vec4 *v, int a, unsigned char side)
{
    if (!Inner(p, v) && !Outer(p, v)) {
        float limit = FUN_001644bc(FUN_000b3c68(p), p->level, p->target) * 0.01f;
        if (a) {
            if (!side) limit *= 2.0f / 3.0f;
        } else limit *= 1.5f;
        if (fabsf(v->x) < limit) return 1;
    }
    return 0;
}
