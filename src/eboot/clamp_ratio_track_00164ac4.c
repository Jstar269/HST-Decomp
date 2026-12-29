/* HSTMATCH module=EBOOT.BIN start=0x00164ac4 end=0x00164c60 symbol=FUN_00164ac4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): records, modifier and limit rows are typed (hst/stat_calc.h); exact match verified; names and types await human review. */
#include "hst/stat_calc.h"

extern StatRecTable *DAT_0034150c;
extern LimitTable *DAT_00341510;
extern float DAT_002e03a8;
extern float DAT_002e03ac;
extern float FUN_000d8334(StatMod *, int);

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}
static inline float ClampR(float v, const float *lo, const float *hi)
{
    return v < *lo ? *lo : (!(v > *hi) ? v : *hi);
}

static inline const LimitRow *RowAt(const LimitRow *rows, unsigned i)
{
    return &rows[i];
}

/* Position of the value between the first and the last of the rows. */
static inline float RowRatio(float v, const LimitRow *rows, unsigned count)
{
    float r = v - rows[0].v[4];

    r /= RowAt(rows, count - 1)->v[4] - rows[0].v[4];
    return r;
}

/* Position of stat 4 between the first and the last limit row, clamped to the global limits. */
float FUN_00164ac4(StatRec *rec, StatMod *mod)
{
    float v;
    int count;
    LimitRow *rows;

    if (mod != 0 && mod->id / 10 == STAT_ID_LAST_GROUP) {
        count = DAT_00341510->count;
        rows = DAT_00341510->rows;
        v = RowAt(rows, count - 1)->v[4];
    } else {
        v = rec->stat4;
        if (mod != 0) {
            if (mod->id >= 0)
                v += StatRecAt(DAT_0034150c, mod->id)->stat4;
            v += FUN_000d8334(mod, 4);
        }
        count = DAT_00341510->count;
        rows = DAT_00341510->rows;
        v = Clamp(v, rows[0].v[4], RowAt(rows, count - 1)->v[4]);
    }
    return ClampR(RowRatio(v, rows, count), &DAT_002e03a8, &DAT_002e03ac);
}
