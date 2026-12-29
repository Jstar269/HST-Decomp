/* HSTMATCH module=EBOOT.BIN start=0x00164740 end=0x001647ec symbol=FUN_00164740 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); twin of src/sharing_main/clamp_ratio_00170bc4.cpp; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern LimitTable *DAT_00341510;
extern float DAT_002e0390;
extern float DAT_002e0394;
extern "C" float FUN_00163bec(StatRec *, StatMod *, int, float, int);

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Position of stat 1 between the first and the last limit row, as a ratio clamped to the global limits. */
extern "C" float FUN_00164740(StatRec *rec, StatMod *mod)
{
    float v = FUN_00163bec(rec, mod, 1, 100.0f, 0);
    float lo = LimitRowAt(DAT_00341510, 0)->v[1];
    float hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[1];
    float r = v - lo;

    r /= hi - lo;
    return Clamp(r, DAT_002e0390, DAT_002e0394);
}
