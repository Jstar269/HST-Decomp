/* HSTMATCH module=EBOOT.BIN start=0x001fa35c end=0x001faa10 symbol=FUN_001fa35c lang=c++ helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Reconstruction by an AI agent from the disassembly; the inlined helpers follow the out-of-line copies in front of it (0x1f9f70, 0x1fa018, 0x1fa0e4, 0x1fa23c, 0x1fa2b4); corrected by an AI agent (Claude Code, claude-opus-5-6): the setup of a player comes from hst/player_setup.h; exact match verified; names and types await human review. */

#include "hst/player_setup.h"
#define ITEM_COUNT 40
#define ITEM_NONE (-1)
#define ENTRY_COUNT 10
#define ENTRY_KIND_SELECT 12 /* kind whose value is mapped to 5, 10 or 1 */
#define PLACE_COUNT 8
#define PLAYER_STRIDE 0x120

struct StatEntry {
    int w00, w04, w08, w0c, w10, w14, w18, w1c, w20, w24, w28, w2c;
    int w30, w34, w38, w3c, w40, w44, w48, w4c, w50, w54, w58;
};

struct StatBlock {
    char pad00[0x18];
    StatEntry entries[4]; /* 0x18 */
    char pad188[8];
    int w190, w194, w198, w19c, w1a0, w1a4, w1a8, w1ac, w1b0, w1b4, w1b8;
    int arr1bc;           /* 0x1bc */
};

struct KindValue {
    int kind;
    int value;
    int unk8;
};

/* Result object of the prize screens. */
struct Prize {
    char pad000[0x54];
    StatBlock stats;             /* 0x054 */
    char pad214[0x3cc - 0x214];
    int player;                  /* 0x3cc */
    int partner;                 /* 0x3d0 */
    char pad3d4[0x51c - 0x3d4];
    int replayed;                /* 0x51c */
    unsigned char committed;     /* 0x520 */
    unsigned char won;           /* 0x521 */
    char pad522[2];
    int rankEvent;               /* 0x524 */
    char pad528[0x596 - 0x528];
    unsigned char hasScore;      /* 0x596 */
    char pad597[0x59c - 0x597];
    unsigned char hasPartner;    /* 0x59c */
    char pad59d[0x5a5 - 0x59d];
    unsigned char doLevel;       /* 0x5a5 */
    unsigned char doStats;       /* 0x5a6 */
    unsigned char doRating;      /* 0x5a7 */
    unsigned char doItems;       /* 0x5a8 */
    unsigned char doStreak;      /* 0x5a9 */
    unsigned char doMoney;       /* 0x5aa */
    unsigned char doParams;      /* 0x5ab */
    unsigned char doRecords;     /* 0x5ac */
    unsigned char doTicket;      /* 0x5ad */
    char pad5ae[0x5bd - 0x5ae];
    unsigned char statsMode;     /* 0x5bd */
    char pad5be[0x5ec - 0x5be];
    float rating;                /* 0x5ec */
    char pad5f0[0xf90 - 0x5f0];
    int items[ITEM_COUNT];       /* 0xf90 */
    char pad1030[0x1040 - 0x1030];
    int streakBase;              /* 0x1040 */
    char pad1044[0x1050 - 0x1044];
    unsigned char streakUp;      /* 0x1050 */
    unsigned char streakReset;   /* 0x1051 */
    char pad1052[0x1098 - 0x1052];
    int money;                   /* 0x1098 */
    char pad109c[0x1110 - 0x109c];
    float param0;                /* 0x1110 */
    char pad1114[0x11f4 - 0x1114];
    float param1;                /* 0x11f4 */
    char pad11f8[0x12e0 - 0x11f8];
    KindValue records[ENTRY_COUNT]; /* 0x12e0 */
    char pad1358[0x81ad - 0x1358];
    unsigned char newBest;       /* 0x81ad */
    char pad81ae[0x81c4 - 0x81ae];
    unsigned char scoreMark;     /* 0x81c4 */
};

struct Rating {
    char pad00[0x1c];
    float value; /* 0x1c */
};

/* Save data of the player. */
struct Save {
    char pad0000[0x1020];
    int tickets;                    /* 0x1020 */
    char pad1024[0x104a - 0x1024];
    signed char places[PLACE_COUNT]; /* 0x104a */
    char pad1052[2];
    int streakBase;                 /* 0x1054 */
    char pad1058[0x1378 - 0x1058];
    Rating rating;                  /* 0x1378 */
    char pad1398[0x33fc - 0x1398];
    unsigned streak;                /* 0x33fc */
};

struct Shared {
    char pad00[0x80];
    Save save; /* 0x80 */
};

struct RankRecord {
    char pad00[10];
    short rank; /* 0x0a */
};

struct Param {
    char pad00[0x38];
};

extern "C" {
extern int DAT_0034a678;
extern unsigned char DAT_003418bc[];
extern PlayerSetup DAT_003417b8[];
extern unsigned char DAT_00341954;
extern unsigned char DAT_00341d88;
extern unsigned char DAT_00341d89;
extern int DAT_00341d8c;
extern void *DAT_003386b0;
extern Shared *DAT_003415a8;
extern unsigned char DAT_003417cc;
extern void *DAT_0034a7ec;
extern int *DAT_00341ccc;
extern signed char DAT_00341c50;
extern unsigned DAT_002ee40c, DAT_002ee410;
extern float DAT_002ee414, DAT_002ee418;
extern int DAT_002ee41c, DAT_002ee420;
extern int DAT_002ee424, DAT_002ee428;
extern int DAT_002ee42c, DAT_002ee430;
extern char DAT_002c6358[], DAT_002c6368[];
int FUN_001fb524(Prize *);
void FUN_0022c4d8(int, int);
void *FUN_0024e064(void);
void FUN_0008882c(void *);
void FUN_0024e07c(void *, int);
void FUN_0024e0ec(void *, int);
Save *FUN_0016bb88(void);
static void FUN_001ef3f8(...) {}
RankRecord *FUN_0027edbc(void *, int);
void FUN_001bda24(Rating *, int, int, int, int, int, int, int,
                  int, int, int, int, int, int, int, int,
                  int, int, int, int, int, int, int, int,
                  int, int, int, int, int, int, int *);
void FUN_001bf9f0(Save *, int, int);
Param *FUN_0016b21c(int);
void FUN_001bbcd4(Param *, float);
void FUN_001bfdd0(Save *, int, int, int);
}

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline unsigned Clamp(const unsigned &v, const unsigned &lo, const unsigned &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}


static inline void SubmitLevel(Prize *self, void *level)
{
    switch (DAT_0034a678) {
    case 0x31:
        if (DAT_003418bc[self->player * PLAYER_STRIDE] == 0) {
            FUN_0008882c(DAT_003386b0);
            FUN_0024e07c(level, FUN_001fb524(self));
            if (self->won != 0)
                FUN_0024e0ec(level, DAT_00341954);
        }
        break;
    }
}

static inline void AddTickets(Save *save, int count)
{
    save->tickets = Clamp(save->tickets + count, DAT_002ee42c, DAT_002ee430);
    FUN_001ef3f8(DAT_002c6358, count, save->tickets);
}

static inline void SubmitStats(Prize *self, Save *save)
{
    StatBlock *blk = &self->stats;
    StatEntry *e = &blk->entries[self->player];
    RankRecord *rec = FUN_0027edbc(DAT_0034a7ec, DAT_003417cc);
    int rank = 0;
    if (rec != 0)
        rank = rec->rank;
    FUN_001bda24(&save->rating, self->statsMode, self->doItems, rank,
                 blk->w190, e->w08, e->w0c, blk->w194,
                 blk->w198, blk->w19c, blk->w1a0, blk->w1a4, blk->w1a8,
                 e->w2c, e->w28, e->w38, e->w3c, e->w40,
                 e->w18, e->w1c, e->w20, e->w24,
                 blk->w1ac, blk->w1b0, e->w14, blk->w1b4,
                 e->w54, e->w58, e->w50, blk->w1b8, &blk->arr1bc);
}

static inline bool IsItem(const int &item) { return item != ITEM_NONE; }

static inline void SubmitStreak(Prize *a, Save *b)
{
    b->streakBase = a->streakBase;
    if (a->won != 0) {
        if (a->streakUp != 0) {
            unsigned v = b->streak + 1;
            b->streak = v < DAT_002ee40c ? DAT_002ee40c : (DAT_002ee410 < v ? DAT_002ee410 : v);
        }
    } else {
        b->streak = 0;
    }
    if (a->streakReset != 0)
        b->streak = 0;
}

static inline void AddMoney(int *money, int amount)
{
    *money += amount;
    *money = Clamp(*money, DAT_002ee424, DAT_002ee428);
    FUN_001ef3f8(DAT_002c6368, amount, *money);
}

static inline int Chara(const PlayerSetup &setup) { return setup.chara; }

static inline void SubmitParams(Prize *self, Param *params)
{
    FUN_001bbcd4(&params[Chara(DAT_003417b8[self->player])], self->param0);
    if (self->hasPartner != 0)
        FUN_001bbcd4(&params[Chara(DAT_003417b8[self->partner])], self->param1);
}

static inline int Kind(const KindValue &o) { return o.kind; }

static inline void SubmitRecords(Prize *self, Save *save)
{
    for (int i = 0; i < ENTRY_COUNT; i++) {
        if (self->records[i].kind == ENTRY_KIND_SELECT) {
            if (self->records[i].value == 1)
                FUN_001bfdd0(save, Kind(self->records[i]), 5, 0);
            else if (self->records[i].value == 2)
                FUN_001bfdd0(save, Kind(self->records[i]), 10, 0);
            else
                FUN_001bfdd0(save, Kind(self->records[i]), 1, 0);
        } else {
            FUN_001bfdd0(save, Kind(self->records[i]), self->records[i].value, 4);
        }
    }
}

static inline void CountPlace(Save *save, int place)
{
    if (place >= 0 && place < PLACE_COUNT)
        save->places[place] = Clamp(save->places[place] + 1, DAT_002ee41c, DAT_002ee420);
}

/* Writes the result of the match into the save data, once: rank event, level, tickets, statistics, rating, items, winning
   streak, money, character values and records. */
extern "C" void FUN_001fa35c(Prize *self)
{
    if (self->committed != 0)
        return;
    self->committed = 1;
    switch (DAT_0034a678) {
    case 0x2a:
        if (DAT_003418bc[self->player * PLAYER_STRIDE] == 0) {
            int event = self->rankEvent;
            FUN_0022c4d8(event, FUN_001fb524(self));
            if (self->hasScore != 0) {
                DAT_00341d88 = 0;
                if (self->newBest != 0) {
                    DAT_00341d8c = FUN_001fb524(self);
                    DAT_00341d89 = self->scoreMark;
                }
            }
        }
        break;
    }
    if (self->doLevel != 0)
        SubmitLevel(self, FUN_0024e064());
    Save *save = FUN_0016bb88();
    Rating *rating = &DAT_003415a8->save.rating;
    if (self->doTicket != 0) {
        if (DAT_003418bc[self->player * PLAYER_STRIDE] == 0)
            AddTickets(FUN_0016bb88(), -1);
    }
    if (self->doStats != 0)
        SubmitStats(self, save);
    if (self->doRating != 0)
        rating->value = Clamp(self->rating, DAT_002ee414, DAT_002ee418);
    if (self->doItems != 0) {
        for (int i = 0; i < ITEM_COUNT; i++) {
            if (IsItem(self->items[i]))
                FUN_001bf9f0(save, self->items[i], 4);
        }
    }
    if (self->doStreak != 0)
        SubmitStreak(self, save);
    if (self->doMoney != 0)
        AddMoney(DAT_00341ccc, self->money);
    if (self->doParams != 0)
        SubmitParams(self, FUN_0016b21c(0));
    if (self->doRecords != 0)
        SubmitRecords(self, save);
    if (self->replayed == 0)
        CountPlace(FUN_0016bb88(), DAT_00341c50);
}
