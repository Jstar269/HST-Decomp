/* HSTMATCH module=EBOOT.BIN start=0x00164290 end=0x0016442c symbol=FUN_00164290 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern "C" {
extern StatRecTable *DAT_0034150c;
extern LimitTable *DAT_00341510;
extern float DAT_002e0380;
extern float DAT_002e0384;
extern float DAT_00341298;
extern float DAT_00341294;
float FUN_000d8334(StatMod *, int);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Stat 4 of a record plus the modifier's terms, clamped to the limit table's range (a modifier of the last group takes
   the last row directly), then clamped to the global bounds and mapped by v / 9 onto the range of two globals. */
extern "C" float FUN_00164290(StatRec *rec, StatMod *mod)
{
    float v;

    if (mod != 0 && mod->id / 10 == STAT_ID_LAST_GROUP) {
        v = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[4];
    } else {
        float x = rec->stat4;
        float lo;
        float hi;
        if (mod != 0) {
            if (mod->id >= 0)
                x += StatRecAt(DAT_0034150c, mod->id)->stat4;
            x += FUN_000d8334(mod, 4);
        }
        lo = LimitRowAt(DAT_00341510, 0)->v[4];
        hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[4];
        v = Clamp(x, lo, hi);
    }
    v = Clamp(v, DAT_002e0380, DAT_002e0384);
    return DAT_00341298 + (v / 9.0f) * (DAT_00341294 - DAT_00341298);
}
