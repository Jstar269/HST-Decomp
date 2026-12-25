/* Stat records, per-record modifiers and the clamp limit tables used by the stat calculations. */
#ifndef HST_STAT_CALC_H
#define HST_STAT_CALC_H

#define STAT_REC_SIZE 0x22c /* size of one stat record in the record table */
#define STAT_LIMIT_COUNT 5  /* stats with a limit column */
#define RANK_ROW_SIZE 0x14  /* bytes per rank row of the bonus table */
#define RANK_BONUS_BASE 0xf0 /* offset of the first stat's bonus within a rank row */

/* A record of base stats, two percent scales at +0x88 and +0x94, then the power percentages of the shots. */
typedef struct StatRec {
    char pad00[0x44];
    float stat0;     /* 0x44 */
    char pad48[4];
    float stat1;     /* 0x4c */
    float stat2;     /* 0x50 */
    float stat3;     /* 0x54 */
    float stat4;     /* 0x58 */
    char pad5c[0x88 - 0x5c];
    float scale88;    /* 0x88 */
    char pad8c[0x94 - 0x8c];
    float scale94;    /* 0x94 */
    char pad98[0xa4 - 0x98];
    float powerA4;    /* 0xa4 */
    char pada8[0xbc - 0xa8];
    float powerBC;    /* 0xbc */
    char padc0[0xdc - 0xc0];
    float powerDC;    /* 0xdc */
    char pade0[0xec - 0xe0];
    float powerEC;    /* 0xec */
    char padf0[0xfc - 0xf0];
    float powerFC;    /* 0xfc */
    char pad100[0x110 - 0x100];
    float power110;   /* 0x110 */
    char pad114[0x128 - 0x114];
    float power128;   /* 0x128 */
    char pad12c[0x13c - 0x12c];
    float power13C;   /* 0x13c */
    char pad140[0x158 - 0x140];
    float power158;   /* 0x158 */
    char pad15c[0x16c - 0x15c];
    float power16C;   /* 0x16c */
    char pad170[0x180 - 0x170];
    float power180;   /* 0x180 */
    char pad184[0x194 - 0x184];
    float power194;   /* 0x194 */
    char pad198[0x1a8 - 0x198];
    float power1A8;   /* 0x1a8 */
    char pad1ac[0x1c0 - 0x1ac];
    float power1C0;   /* 0x1c0 */
    char pad1c4[0x1d8 - 0x1c4];
    float power1D8;   /* 0x1d8 */
    char pad1dc[0x1ec - 0x1dc];
    float power1EC;   /* 0x1ec */
    char pad1f0[0x200 - 0x1f0];
    float power200;   /* 0x200 */
    char pad204[0x214 - 0x204];
    float power214;   /* 0x214 */
    char pad218[STAT_REC_SIZE - 0x218];
} StatRec;

/* The modifier whose id selects a record and whose rank selects a row of bonuses. */
typedef struct StatMod {
    char pad00[10];
    short id;         /* 0x0a */
    char pad0c[0xa0 - 0xc];
    signed char rank; /* 0xa0 */
} StatMod;

/* One row of the limit table: a value per stat. */
typedef struct LimitRow {
    float v[STAT_LIMIT_COUNT];
} LimitRow;

/* Table header: rows of `base`, `count` of them; `index` maps an id to a row. */
typedef struct StatRecTable {
    char *base;      /* 0x00 records of STAT_REC_SIZE bytes */
    int count;       /* 0x04 */
    int pad08;       /* 0x08 */
    short *index;    /* 0x0c */
    unsigned int indexSize; /* 0x10 */
} StatRecTable;

typedef struct LimitTable {
    char *base;      /* 0x00 rows of LimitRow: first = minimum, last = maximum */
    int count;       /* 0x04 */
} LimitTable;

/* The record for a modifier id, and the limit row `row` of a limit table. */
#define STAT_REC_AT(tbl, id) ((StatRec *)((tbl)->base + (tbl)->index[id] * STAT_REC_SIZE))
#define LIMIT_ROW_AT(tbl, row) ((LimitRow *)((tbl)->base + (row) * sizeof(LimitRow)))

#endif
