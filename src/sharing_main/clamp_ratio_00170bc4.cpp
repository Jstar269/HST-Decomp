/* HSTMATCH module=hstp_trans_main.prx start=0x00170bc4 end=0x00170c70 symbol=FUN_00170bc4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); twin of src/eboot/clamp_ratio_00164740.cpp; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern LimitTable *DAT_003ea850;
extern float DAT_0038794c;
extern float DAT_00387950;
extern "C" float FUN_0017020c(StatRec *, StatMod *, int, float, int);

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Position of stat 1 between the first and the last limit row, as a ratio clamped to the global limits. */
extern "C" float FUN_00170bc4(StatRec *rec, StatMod *mod)
{
    float v = FUN_0017020c(rec, mod, 1, 100.0f, 0);
    float lo = LimitRowAt(DAT_003ea850, 0)->v[1];
    float hi = LimitRowAt(DAT_003ea850, DAT_003ea850->count - 1)->v[1];
    float r = v - lo;

    r /= hi - lo;
    return Clamp(r, DAT_0038794c, DAT_00387950);
}
