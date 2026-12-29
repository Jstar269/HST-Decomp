/* HSTMATCH module=hstp_trans_main.prx start=0x001703f0 end=0x00170550 symbol=FUN_001703f0 lang=c99 */
/* Reconstruction by an AI agent: port of clamp_value_00163d68.c from the other module, addresses and asserts taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared typed tables of hst/stat_calc.h (records, limit rows, rank bonuses) instead of byte offsets; exact match verified; names and types await human review. */
extern const char DAT_002d2294[];
extern const char DAT_002d2274[];
extern const char DAT_002d2264[];
extern void FUN_001701e0(const char *, ...);
extern const char DAT_002d2238[];
extern const char DAT_002d2214[];
extern const char DAT_002d2204[];
#include "hst/stat_calc.h"

extern StatRecTable *DAT_003ea84c;
extern LimitTable *DAT_003ea850;
extern RankTable *DAT_003f4914;
extern float FUN_000dc138(StatMod *, int);

static inline StatRec *CheckedStat(StatRecTable *table, int id)
{
    if (!(0 <= id && (unsigned)id < table->indexSize)) {
        FUN_001701e0(DAT_002d2294, DAT_002d2274, DAT_002d2264, 231);
        for (;;) {}
    }
    return StatRecAt(table, id);
}

static inline float RankBonus(int rank, RankTable *table)
{
    if (!((unsigned)rank < 30)) {
        FUN_001701e0(DAT_002d2238, DAT_002d2214, DAT_002d2204, 103);
        for (;;) {}
    }
    return table->bonus[rank].v[2];
}

/* Stat 2 of a record plus the modifier's record, call result and rank bonus, clamped to the limit table's range. */
float FUN_001703f0(StatRec *rec, StatMod *mod)
{
    float v = rec->stat2;
    float lo;
    float hi;

    if (mod != 0) {
        if (mod->id >= 0)
            v += CheckedStat(DAT_003ea84c, mod->id)->stat2;
        v += FUN_000dc138(mod, 2);
        v += RankBonus(mod->rank, DAT_003f4914);
    }
    lo = LimitRowAt(DAT_003ea850, 0)->v[2];
    hi = LimitRowAt(DAT_003ea850, DAT_003ea850->count - 1)->v[2];
    return v < lo ? lo : (!(v > hi) ? v : hi);
}
