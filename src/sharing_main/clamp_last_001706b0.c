/* HSTMATCH module=hstp_trans_main.prx start=0x001706b0 end=0x00170810 symbol=FUN_001706b0 lang=c99 */
/* Reconstruction by an AI agent: port of clamp_last_00163f58.c from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared typed tables of hst/stat_calc.h (records, limit rows, rank bonuses) instead of byte offsets; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

#define MOD_ID_NO_LIMIT 0x32 /* id / 10 value that returns the limit table's maximum directly */

extern StatRecTable *DAT_003ea84c;
extern LimitTable *DAT_003ea850;
extern const char DAT_002d2264[];
extern const char DAT_002d2274[];
extern const char DAT_002d2294[];
extern float FUN_000dc138(StatMod *, int);
extern void FUN_001701e0(const char *, ...);

static inline StatRec *CheckedStat(StatRecTable *table, int id)
{
    if (!(0 <= id && (unsigned)id < table->indexSize)) {
        FUN_001701e0(DAT_002d2294, DAT_002d2274, DAT_002d2264, 231);
        for (;;) {}
    }
    return StatRecAt(table, id);
}

/* Stat 4 of a record plus the modifier's record and call result, clamped to the limit table's range. */
float FUN_001706b0(StatRec *rec, StatMod *mod)
{
    float v;
    float lo;
    float hi;

    if (mod != 0 && mod->id / 10 == MOD_ID_NO_LIMIT)
        return LimitRowAt(DAT_003ea850, DAT_003ea850->count - 1)->v[4];
    v = rec->stat4;
    if (mod != 0) {
        if (mod->id >= 0)
            v += CheckedStat(DAT_003ea84c, mod->id)->stat4;
        v += FUN_000dc138(mod, 4);
    }
    lo = LimitRowAt(DAT_003ea850, 0)->v[4];
    hi = LimitRowAt(DAT_003ea850, DAT_003ea850->count - 1)->v[4];
    return v < lo ? lo : v > hi ? hi : v;
}
