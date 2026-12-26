/* HSTMATCH module=hstp_trans_main.prx start=0x00170038 end=0x001701e0 symbol=FUN_00170038 lang=c99 */
/* Reconstruction by an AI agent: port of clamp_first_00163aac.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

#define MOD_ID_NO_LIMIT 0x32 /* id / 10 value that returns the limit table's minimum directly */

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
    return table->rows[rank].v[0];
}

/* Stat 0 of a record plus the modifier's record, bonus and rank row, clamped to the limit table's range. */
float FUN_00170038(StatRec *rec, StatMod *mod)
{
    float v;
    float lo;
    float hi;

    if (mod != 0 && mod->id / 10 == MOD_ID_NO_LIMIT)
        return LIMIT_ROW_AT(DAT_003ea850, 0)->v[0];
    v = rec->stat0;
    if (mod != 0) {
        if (mod->id >= 0)
            v += CheckedStat(DAT_003ea84c, mod->id)->stat0;
        v += FUN_000dc138(mod, 0);
        v += RankBonus(mod->rank, DAT_003f4914);
    }
    lo = LIMIT_ROW_AT(DAT_003ea850, 0)->v[0];
    hi = LIMIT_ROW_AT(DAT_003ea850, DAT_003ea850->count - 1)->v[0];
    return v < lo ? lo : (!(v > hi) ? v : hi);
}
