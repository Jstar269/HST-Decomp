/* HSTMATCH module=EBOOT.BIN start=0x00163bec end=0x00163d68 symbol=FUN_00163bec lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the shared typed tables of hst/stat_calc.h (records, limit rows, rank bonuses) instead of byte offsets; exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern StatRecTable *DAT_0034150c;
extern LimitTable *DAT_00341510;
extern RankTable *DAT_0034b5d4;
extern float FUN_000d8334(StatMod *, int);

/* Stat 1 of a record plus the modifier's terms, scaled by two percentages, clamped to the limit table's range. */
float FUN_00163bec(StatRec *rec, StatMod *mod, int skip_scale, float percent, int use_alt_scale)
{
    float v = rec->stat1;
    float lo;
    float hi;

    if (mod != 0) {
        if (mod->id >= 0)
            v += StatRecAt(DAT_0034150c, mod->id)->stat1;
        v += FUN_000d8334(mod, 1);
        v += DAT_0034b5d4->bonus[mod->rank].v[1];
    }
    if (skip_scale == 0) {
        if (use_alt_scale != 0)
            v *= rec->scale94 * 0.01f;
        else
            v *= rec->scale88 * 0.01f;
    }
    v *= percent * 0.01f;
    lo = LimitRowAt(DAT_00341510, 0)->v[1];
    hi = LimitRowAt(DAT_00341510, DAT_00341510->count - 1)->v[1];
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}
