/* Stat records, per-record modifiers and the clamp limit tables used by the stat calculations. */
#ifndef HST_STAT_CALC_H
#define HST_STAT_CALC_H

#define STAT_REC_SIZE 0x22c /* size of one stat record in the record table */
#define STAT_LIMIT_COUNT 5  /* stats with a limit column */
#define STAT_RANK_COUNT 30  /* ranks with a row of bonuses */
#define STAT_ID_LAST_GROUP 50 /* id / 10 of the modifiers that take the last limit row directly */

/* A record of base stats, two percent scales at +0x88 and +0x94, then for each shot the percentages (some of them plain
   values) of its speed, lift, curve and power. The names carry the offset. */
typedef struct StatRec {
    char pad00[0x24];
    float standReach; /* 0x24 centimetres below the player that are hit standing */
    char pad28[4];
    float sideReach; /* 0x2c centimetres */
    char pad30[0x3c - 0x30];
    float jumpReach; /* 0x3c centimetres */
    char pad40[4];
    float stat0;     /* 0x44 */
    char pad48[4];
    float stat1;     /* 0x4c */
    float stat2;     /* 0x50 */
    float stat3;     /* 0x54 */
    float stat4;     /* 0x58 */
    char pad5c[0x70 - 0x5c];
    float earlySpeed;  /* 0x70 */
    float earlyLift;   /* 0x74 */
    float lateSpeed;   /* 0x78 */
    float lateLift;    /* 0x7c */
    float backSpeed;   /* 0x80 */
    float backLift;    /* 0x84 */
    float scale88;     /* 0x88 */
    float highBackSpeed;/* 0x8c */
    float highBackLift;/* 0x90 */
    float scale94;     /* 0x94 */
    char pad98[0x9c - 0x98];
    float speed9C;     /* 0x9c */
    float liftA0;      /* 0xa0 */
    float powerA4;     /* 0xa4 */
    char pada8[0xac - 0xa8];
    float speedMinAC;  /* 0xac */
    float speedMaxB0;  /* 0xb0 */
    float liftMinB4;   /* 0xb4 */
    float liftMaxB8;   /* 0xb8 */
    float powerBC;     /* 0xbc */
    short movableMinC0; /* 0xc0 movable: frame of the motion of a shot from which the player may run again */
    short movableMaxC2; /* 0xc2 */
    char padc4[0xd0 - 0xc4];
    float speedD0;     /* 0xd0 */
    float liftD4;      /* 0xd4 */
    float curveD8;     /* 0xd8 */
    float powerDC;     /* 0xdc */
    int movableE0;      /* 0xe0 */
    float speedE4;     /* 0xe4 */
    float curveE8;     /* 0xe8 */
    float powerEC;     /* 0xec */
    int movableF0;      /* 0xf0 */
    float speedF4;     /* 0xf4 */
    float curveF8;     /* 0xf8 */
    float powerFC;     /* 0xfc */
    int movable100;     /* 0x100 */
    float speed104;    /* 0x104 */
    float lift108;     /* 0x108 */
    float curve10C;    /* 0x10c */
    float power110;    /* 0x110 */
    char pad114[4];
    int movable118;     /* 0x118 */
    float speed11C;    /* 0x11c */
    float lift120;     /* 0x120 */
    float curve124;    /* 0x124 */
    float power128;    /* 0x128 */
    int movable12C;     /* 0x12c */
    float speed130;    /* 0x130 */
    float lift134;     /* 0x134 */
    float curve138;    /* 0x138 */
    float power13C;    /* 0x13c */
    float height140;   /* 0x140 */
    float height144;   /* 0x144 */
    int movable148;     /* 0x148 */
    float speed14C;    /* 0x14c */
    float lift150;     /* 0x150 */
    float curve154;    /* 0x154 */
    float power158;    /* 0x158 */
    int movable15C;     /* 0x15c */
    float speed160;    /* 0x160 */
    float lift164;     /* 0x164 */
    float curve168;    /* 0x168 */
    float power16C;    /* 0x16c */
    int movable170;     /* 0x170 */
    float speed174;    /* 0x174 */
    float lift178;     /* 0x178 */
    float curve17C;    /* 0x17c */
    float power180;    /* 0x180 */
    char pad184[4];
    int movable188;     /* 0x188 */
    float speed18C;    /* 0x18c */
    float curve190;    /* 0x190 */
    float power194;    /* 0x194 */
    int movable198;     /* 0x198 */
    float speed19C;    /* 0x19c */
    float lift1A0;     /* 0x1a0 */
    float curve1A4;    /* 0x1a4 */
    float power1A8;    /* 0x1a8 */
    char pad1ac[4];
    int movable1B0;     /* 0x1b0 */
    float speed1B4;    /* 0x1b4 */
    float lift1B8;     /* 0x1b8 */
    float curve1BC;    /* 0x1bc */
    float power1C0;    /* 0x1c0 */
    char pad1c4[4];
    int movable1C8;     /* 0x1c8 */
    float speed1CC;    /* 0x1cc */
    float lift1D0;     /* 0x1d0 */
    float curve1D4;    /* 0x1d4 */
    float power1D8;    /* 0x1d8 */
    int movable1DC;     /* 0x1dc */
    float speed1E0;    /* 0x1e0 */
    float lift1E4;     /* 0x1e4 */
    float curve1E8;    /* 0x1e8 */
    float power1EC;    /* 0x1ec */
    char pad1f0[0x1f4 - 0x1f0];
    float speed1F4;    /* 0x1f4 */
    float lift1F8;     /* 0x1f8 */
    float curve1FC;    /* 0x1fc */
    float power200;    /* 0x200 */
    char pad204[0x208 - 0x204];
    float speed208;    /* 0x208 */
    float lift20C;     /* 0x20c */
    float curve210;    /* 0x210 */
    float power214;    /* 0x214 */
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

/* The rank table: what a rank needs, then the bonus per stat of each rank. */
typedef struct RankTable {
    char pad00[0xf0];
    LimitRow bonus[STAT_RANK_COUNT]; /* 0xf0 */
} RankTable;

/* Table header: `count` records; `index` maps an id to a record. */
typedef struct StatRecTable {
    StatRec *records; /* 0x00 */
    int count;       /* 0x04 */
    int pad08;       /* 0x08 */
    short *index;    /* 0x0c */
    unsigned int indexSize; /* 0x10 */
} StatRecTable;

typedef struct LimitTable {
    LimitRow *rows;  /* 0x00 first = minimum, last = maximum */
    int count;       /* 0x04 */
} LimitTable;

/* The record for a modifier id. */
static inline StatRec *StatRecAt(StatRecTable *table, int id)
{
    return &table->records[table->index[id]];
}

/* Row `row` of a limit table. */
static inline LimitRow *LimitRowAt(LimitTable *table, int row)
{
    return &table->rows[row];
}

#endif
