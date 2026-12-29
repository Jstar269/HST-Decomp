/* HSTMATCH module=EBOOT.BIN start=0x001640d0 end=0x00164290 symbol=FUN_001640d0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern "C" {
extern StatRecTable *DAT_0034150c;
extern LimitTable *DAT_00341510;
extern float DAT_002e0378;
extern float DAT_002e037c;
extern float DAT_0034128c;
extern float DAT_00341290;
extern float DAT_003414e4;
float FUN_000d8334(StatMod *, int);
}

static inline float Clamp(float v, const float &lo, const float &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

/* Stat 4 of a record plus the modifier's terms, clamped to the limit table's range. */
static inline float Stat4(StatRec *rec, StatMod *mod)
{
    float v;
    float lo;
    float hi;

    if (mod != 0 && mod->id / 10 == STAT_ID_LAST_GROUP)
        return LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[4];
    v = rec->stat4;
    if (mod != 0) {
        if (mod->id >= 0)
            v += StatRecAt(DAT_0034150c, mod->id)->stat4;
        v += FUN_000d8334(mod, 4);
    }
    lo = LimitRowAt(DAT_00341510, 0)->v[4];
    hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[4];
    return v < lo ? lo : (v > hi ? hi : v);
}

/* The stat clamped to the global bounds and mapped by v / 9 onto the range of two globals; level 1 and 2 add a bonus. */
extern "C" float FUN_001640d0(StatRec *rec, StatMod *mod, unsigned level)
{
    float v = Stat4(rec, mod);

    v = Clamp(v, DAT_002e0378, DAT_002e037c);
    v = DAT_00341290 + (v / 9.0f) * (DAT_0034128c - DAT_00341290);
    if (level - 1 < 2)
        v = v + DAT_003414e4;
    return v;
}
