/* HSTMATCH module=EBOOT.BIN start=0x0016461c end=0x001646a0 symbol=FUN_0016461c lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern LimitTable *DAT_00341510;

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

/* Distance of stat 2 from the last limit row, doubled and rounded to an int. */
int FUN_0016461c(StatRec *rec)
{
    float v = rec->stat2;
    float lo = LimitRowAt(DAT_00341510, 0)->v[2];
    float hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[2];

    return (int)((hi - Clamp(v, lo, hi)) * 2.0f + 0.5f);
}
