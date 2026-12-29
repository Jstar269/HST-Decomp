/* HSTMATCH module=EBOOT.BIN start=0x001644bc end=0x0016461c symbol=FUN_001644bc lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); exact match verified; names and types await human review. */
#include "hst/stat_calc.h"
#include "hst/stat_curve.h"

extern StatRecTable *DAT_0034150c;
extern LimitTable *DAT_00341510;
extern RankTable *DAT_0034b5d4;
extern float DAT_003414dc[]; /* percent scale per level */
extern float FUN_000d8334(StatMod *, int);

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* The sideways reach: the record's own, plus twice the clamped stat 2, scaled by the percent of level 1 or 2. */
float FUN_001644bc(StatRec *rec, int level, StatMod *mod)
{
    float v = rec->stat2;
    float lo;
    float hi;
    float res;
    int n;

    if (mod != 0) {
        if (mod->id >= 0)
            v += StatRecAt(DAT_0034150c, mod->id)->stat2;
        v += FUN_000d8334(mod, 2);
        v += DAT_0034b5d4->bonus[mod->rank].v[2];
    }
    lo = LimitRowAt(DAT_00341510, 0)->v[2];
    hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[2];
    res = 2.0f * Clamp(v, lo, hi);
    n = level - 1;
    if (n >= 0 && (unsigned)n < STAT_LEVEL_COUNT)
        res = res * (DAT_003414dc[n] * 0.01f);
    return rec->sideReach + res;
}
