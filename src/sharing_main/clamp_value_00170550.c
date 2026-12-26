/* HSTMATCH module=hstp_trans_main.prx start=0x00170550 end=0x001706b0 symbol=FUN_00170550 lang=c99 */
/* Reconstruction by an AI agent: port of clamp_value_00163e60.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

struct RankBonusRow {
    float v[STAT_LIMIT_COUNT];
};

struct RankBonusTable {
    char pad00[RANK_BONUS_BASE];
    struct RankBonusRow rows[30];
};

extern StatRecTable *DAT_003ea84c;
extern LimitTable *DAT_003ea850;
extern struct RankBonusTable *DAT_003f4914;
extern const char DAT_002d2204[];
extern const char DAT_002d2214[];
extern const char DAT_002d2238[];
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
    return STAT_REC_AT(table, id);
}

static inline float RankBonus(int rank, struct RankBonusTable *table)
{
    if (!((unsigned)rank < 30)) {
        FUN_001701e0(DAT_002d2238, DAT_002d2214, DAT_002d2204, 103);
        for (;;) {}
    }
    return table->rows[rank].v[3];
}

/* Stat 3 of a record plus the modifier's record, call result and rank bonus, clamped to the limit table's range. */
float FUN_00170550(StatRec *rec, StatMod *mod)
{
    float v = rec->stat3;
    float lo;
    float hi;

    if (mod != 0) {
        if (mod->id >= 0)
            v += CheckedStat(DAT_003ea84c, mod->id)->stat3;
        v += FUN_000dc138(mod, 3);
        v += RankBonus(mod->rank, DAT_003f4914);
    }
    lo = LIMIT_ROW_AT(DAT_003ea850, 0)->v[3];
    hi = LIMIT_ROW_AT(DAT_003ea850, DAT_003ea850->count - 1)->v[3];
    return v < lo ? lo : (!(v > hi) ? v : hi);
}
