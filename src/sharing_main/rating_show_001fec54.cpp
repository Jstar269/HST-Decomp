/* HSTMATCH module=hstp_trans_main.prx start=0x001fec54 end=0x001ff3b8 symbol=FUN_001fec54 lang=c++ rodata=0x002d9440 */
/* Reconstruction by an AI agent: port of rating_show_001f0850.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char u8;

struct Bits {
    signed char lo : 2;
    signed char mode : 2;
    signed char hi : 4;
};

struct Config {
    char pad[0x8b];
    Bits bits;
};

struct View;
struct CsvReader;

struct Params {
    char pad00[0x90];
    CsvReader *csv;   /* 0x90 */
};

struct IntVec {
    int *data;
    unsigned size;
    unsigned cap;
};

struct RatingRules {
    char pad00[0x2c];
    float start[10];  /* 0x2c rating at which each level starts */
};

/* Result of rating_change_001f5980.cpp for one of the player's two characters. */
struct RatingChange {
    u8 full;        /* 0x00 */
    u8 bonus;       /* 0x01 */
    float now;      /* 0x04 */
    float low;      /* 0x08 goal without the bonuses */
    float high;     /* 0x0c goal */
    float from;     /* 0x10 */
    float to;       /* 0x14 */
    float shown;    /* 0x18 value on the bar */
    int level;      /* 0x1c */
    int lowLevel;   /* 0x20 */
    int highLevel;  /* 0x24 */
    IntVec reasons; /* 0x28 message of each bonus */
    int reason;     /* 0x34 next message */
    u8 told;        /* 0x38 the messages were shown */
    char pad39[0xe4 - 0x39];
};

struct Scene {
    char pad0000[0x44];
    int started;           /* 0x0044 */
    char pad0048[0x3cc - 0x48];
    int player;            /* 0x03cc */
    int partner;           /* 0x03d0 */
    char pad03d4[0x3e8 - 0x3d4];
    int unk3e8[4];         /* 0x03e8 */
    int focus[4];          /* 0x03f8 */
    char pad0408[0x510 - 0x408];
    View *view;            /* 0x0510 */
    char pad0514[0x584 - 0x514];
    Params *params;        /* 0x0584 */
    char pad0588[0x58c - 0x588];
    u8 busy;               /* 0x058c */
    char pad058d[0x59b - 0x58d];
    u8 hasPlayer;          /* 0x059b */
    u8 hasPartner;         /* 0x059c */
    char pad059d[0x5b8 - 0x59d];
    int sound;             /* 0x05b8 */
    char pad05bc[0x10fc - 0x5bc];
    RatingChange rows[2];  /* 0x10fc */
    int state;             /* 0x12c4 */
    int row;               /* 0x12c8 */
    int count;             /* 0x12cc */
    int unk12d0;           /* 0x12d0 */
    int unk12d4;           /* 0x12d4 */
    u8 unk12d8;            /* 0x12d8 */
};

enum {
    BAR_WAIT = 0,
    BAR_RUN = 1,
    BAR_LEVEL_UP = 2,
    BAR_NEXT = 3,
    BAR_NEXT_WAIT = 4,
    BAR_BONUS = 5,
    BAR_REASON = 6,
    BAR_REASON_WAIT = 7,
    BAR_END = 8
};

#define LEVEL_COUNT 10

extern "C" {
extern char DAT_003eaad8[];
extern Config *DAT_003751d4;
extern RatingRules *DAT_003f3aac;
extern const int DAT_003967ec;
extern const char DAT_003967f0[], DAT_003967d8[];
void FUN_001eec00(View *, int);
void FUN_00202cdc(Scene *, int);
void FUN_001f0be4(View *);
void FUN_001f2e60(View *, int, float, int);
void FUN_001f33a0(View *);
void FUN_001f0b34(View *);
float FUN_00066bb0(CsvReader *, const char *, int);
int FUN_00066a84(CsvReader *, const char *, int);
void FUN_00209b1c(Scene *);
int FUN_0025df78(RatingRules *, float);
void FUN_00209c50(Scene *, int);
void FUN_001f3434(View *);
void FUN_00209b64(Scene *);
void FUN_001f2f7c(View *, float, int);
void FUN_001f3544(View *);
int FUN_00209ff0(RatingChange *);
int FUN_00209fdc(RatingChange *);
int FUN_001c0bb0(void *, int);
void FUN_001f3268(View *, int);
void FUN_001f3688(View *);
int FUN_00209c04(Scene *);
void FUN_001bfc3c(void *, int);
void FUN_00201c30(Scene *);
void FUN_002031c4(Scene *);
void FUN_00202d34(Scene *);
void FUN_00209b70(Scene *);
}

static inline int Clamp(const int &v, const int &lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline float LevelStart(RatingRules *rules, int level)
{
    if (level > 0 && level < LEVEL_COUNT)
        return rules->start[level];
    return 0.0f;
}

static inline bool Pressed(Scene *self)
{
    bool go;
    if (self->busy != 0)
        go = false;
    else
        go = DAT_003751d4->bits.mode == 0;
    return go;
}

static inline void Leave(Scene *self)
{
    if (Pressed(self)) {
        FUN_001bfc3c(DAT_003eaad8, 3);
        FUN_00201c30(self);
        for (int i = 0; i < 4; i++) {
            self->focus[i] = 0;
            self->unk3e8[i] = 0;
        }
    }
}

/* Shows how the ratings of the player's characters rise: the bar runs to the goal, stops at every new level and tells
   the reasons of the bonuses, first for the player and then for the partner. */
extern "C" void FUN_001fec54(Scene *self)
{
    if (self->started == 0) {
        self->row = 0;
        self->unk12d8 = 0;
        self->unk12d4 = 0;
        self->state = BAR_WAIT;
        self->count = 0;
        FUN_001eec00(self->view, 2);
        FUN_00202cdc(self, 0);
        if (self->hasPlayer != 0 && self->hasPartner != 0)
            self->row = 0;
        else if (self->hasPlayer != 0 && self->hasPartner == 0)
            self->row = 0;
        else if (self->hasPlayer == 0 && self->hasPartner != 0)
            self->row = 1;
        else
            self->row = 0;
        FUN_001f0be4(self->view);
        if (self->row == 1) {
            FUN_001f2e60(self->view, self->partner, self->rows[self->row].shown, 0);
            self->focus[self->partner] = 1;
        } else {
            FUN_001f2e60(self->view, self->player, self->rows[self->row].shown, 0);
            self->focus[self->player] = 1;
        }
        FUN_001f33a0(self->view);
    }
    switch (self->state) {
    case BAR_WAIT:
        if (++self->count == 30) {
            self->state = BAR_RUN;
            FUN_001f0b34(self->view);
        }
        break;
    case BAR_RUN: {
        bool reached = false;
        bool levelUp = false;
        float speed = FUN_00066bb0(self->params->csv, DAT_003967f0, 1);
        bool draw = true;
        RatingChange *row = &self->rows[self->row];
        float goal = row->high;
        bool first = false;
        if (row->bonus != 0 && row->told == 0) {
            goal = row->low;
            first = true;
        }
        FUN_00209b1c(self);
        row->shown += speed;
        if (row->shown >= goal) {
            row->shown = goal;
            reached = true;
        }
        if (!reached && Pressed(self)) {
            float next = LevelStart(DAT_003f3aac, Clamp(row->level + 1, DAT_003967ec, LEVEL_COUNT - 1));
            if (next > goal)
                next = goal;
            row->shown = next;
        }
        int level = FUN_0025df78(DAT_003f3aac, row->shown);
        if (row->level < level) {
            levelUp = true;
            draw = false;
            FUN_00209c50(self, level);
            FUN_001f3434(self->view);
            FUN_001f0be4(self->view);
        }
        if (reached && !levelUp) {
            if (first) {
                FUN_00209b64(self);
                self->state = BAR_BONUS;
                self->count = 0;
                FUN_001f0be4(self->view);
            } else if (self->hasPartner != 0 && self->row == 0) {
                self->row++;
                self->count = 0;
                self->state = BAR_NEXT;
                self->focus[self->player] = -1;
            } else {
                self->state = BAR_END;
                FUN_001f0b34(self->view);
                self->focus[self->player] = -1;
                self->focus[self->partner] = -1;
            }
        }
        if (draw)
            FUN_001f2f7c(self->view, row->shown, 0);
        break;
    }
    case BAR_LEVEL_UP: {
        FUN_00209b64(self);
        RatingChange *row = &self->rows[self->row];
        int count = ++self->count;
        if (count == FUN_00066a84(self->params->csv, DAT_003967d8, 1) + 1)
            FUN_001f3544(self->view);
        if (self->count == 60) {
            if (FUN_00209ff0(row) == FUN_00209fdc(row)) {
                FUN_00209c50(self, FUN_00209fdc(row));
            } else {
                self->state = BAR_RUN;
                FUN_001f2f7c(self->view, row->shown, 0);
                FUN_001f0b34(self->view);
            }
        }
        break;
    }
    case BAR_NEXT:
        FUN_00209b64(self);
        if (++self->count == 20) {
            self->state = BAR_NEXT_WAIT;
            self->count = 0;
            RatingChange *row = &self->rows[self->row];
            FUN_001f2e60(self->view, self->partner, row->shown, 0);
            self->focus[self->partner] = 1;
        }
        break;
    case BAR_NEXT_WAIT:
        if (++self->count == 20) {
            self->state = BAR_RUN;
            self->count = 0;
        }
        break;
    case BAR_BONUS:
        if (++self->count > 30) {
            self->state = BAR_REASON;
            self->count = 0;
        }
        break;
    case BAR_REASON: {
        RatingChange *row = &self->rows[self->row];
        self->sound = FUN_001c0bb0(DAT_003eaad8, 12);
        FUN_001f3268(self->view, row->reasons.data[row->reason]);
        FUN_001f3688(self->view);
        row->reason++;
        self->state = BAR_REASON_WAIT;
        self->count = 0;
        break;
    }
    case BAR_REASON_WAIT:
        if (++self->count > 45) {
            RatingChange *row = &self->rows[self->row];
            if (row->reason >= row->reasons.size) {
                row->told = 1;
                self->state = BAR_RUN;
                self->count = 0;
                FUN_001f3268(self->view, 0);
                FUN_001f0b34(self->view);
            } else {
                self->state = BAR_REASON;
                self->count = 0;
            }
        }
        break;
    case BAR_END:
        FUN_00209b64(self);
        if (FUN_00209c04(self))
            Leave(self);
        break;
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
    FUN_00209b70(self);
}
