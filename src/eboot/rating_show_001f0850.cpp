/* HSTMATCH module=EBOOT.BIN start=0x001f0850 end=0x001f0fb4 symbol=FUN_001f0850 lang=c++ rodata=0x002c8fa8 */
/* Reconstruction by an AI agent from the disassembly (row record of rating_change_001f5980.cpp); exact match verified; names and types await human review. */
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
extern char DAT_0034179c[];
extern Config *DAT_002cfc8c;
extern RatingRules *DAT_0034a77c;
extern const int DAT_002ee844;
extern const char DAT_002ee848[], DAT_002ee830[];
void FUN_001e09dc(View *, int);
void FUN_001f474c(Scene *, int);
void FUN_001e2990(View *);
void FUN_001e4c48(View *, int, float, int);
void FUN_001e5188(View *);
void FUN_001e28e0(View *);
float FUN_000657e4(CsvReader *, const char *, int);
int FUN_00065740(CsvReader *, const char *, int);
void FUN_001fb404(Scene *);
int FUN_0024dd40(RatingRules *, float);
void FUN_001fb538(Scene *, int);
void FUN_001e521c(View *);
void FUN_001fb44c(Scene *);
void FUN_001e4d64(View *, float, int);
void FUN_001e532c(View *);
int FUN_001fb8d8(RatingChange *);
int FUN_001fb8c4(RatingChange *);
int FUN_001b2af0(void *, int);
void FUN_001e5050(View *, int);
void FUN_001e5470(View *);
int FUN_001fb4ec(Scene *);
void FUN_001b1c44(void *, int);
void FUN_001f3770(Scene *);
void FUN_001f4bfc(Scene *);
void FUN_001f47a4(Scene *);
void FUN_001fb458(Scene *);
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
        go = DAT_002cfc8c->bits.mode == 0;
    return go;
}

static inline void Leave(Scene *self)
{
    if (Pressed(self)) {
        FUN_001b1c44(DAT_0034179c, 3);
        FUN_001f3770(self);
        for (int i = 0; i < 4; i++) {
            self->focus[i] = 0;
            self->unk3e8[i] = 0;
        }
    }
}

/* Shows how the ratings of the player's characters rise: the bar runs to the goal, stops at every new level and tells
   the reasons of the bonuses, first for the player and then for the partner. */
extern "C" void FUN_001f0850(Scene *self)
{
    if (self->started == 0) {
        self->row = 0;
        self->unk12d8 = 0;
        self->unk12d4 = 0;
        self->state = BAR_WAIT;
        self->count = 0;
        FUN_001e09dc(self->view, 2);
        FUN_001f474c(self, 0);
        if (self->hasPlayer != 0 && self->hasPartner != 0)
            self->row = 0;
        else if (self->hasPlayer != 0 && self->hasPartner == 0)
            self->row = 0;
        else if (self->hasPlayer == 0 && self->hasPartner != 0)
            self->row = 1;
        else
            self->row = 0;
        FUN_001e2990(self->view);
        if (self->row == 1) {
            FUN_001e4c48(self->view, self->partner, self->rows[self->row].shown, 0);
            self->focus[self->partner] = 1;
        } else {
            FUN_001e4c48(self->view, self->player, self->rows[self->row].shown, 0);
            self->focus[self->player] = 1;
        }
        FUN_001e5188(self->view);
    }
    switch (self->state) {
    case BAR_WAIT:
        if (++self->count == 30) {
            self->state = BAR_RUN;
            FUN_001e28e0(self->view);
        }
        break;
    case BAR_RUN: {
        bool reached = false;
        bool levelUp = false;
        float speed = FUN_000657e4(self->params->csv, DAT_002ee848, 1);
        bool draw = true;
        RatingChange *row = &self->rows[self->row];
        float goal = row->high;
        bool first = false;
        if (row->bonus != 0 && row->told == 0) {
            goal = row->low;
            first = true;
        }
        FUN_001fb404(self);
        row->shown += speed;
        if (row->shown >= goal) {
            row->shown = goal;
            reached = true;
        }
        if (!reached && Pressed(self)) {
            float next = LevelStart(DAT_0034a77c, Clamp(row->level + 1, DAT_002ee844, LEVEL_COUNT - 1));
            if (next > goal)
                next = goal;
            row->shown = next;
        }
        int level = FUN_0024dd40(DAT_0034a77c, row->shown);
        if (row->level < level) {
            levelUp = true;
            draw = false;
            FUN_001fb538(self, level);
            FUN_001e521c(self->view);
            FUN_001e2990(self->view);
        }
        if (reached && !levelUp) {
            if (first) {
                FUN_001fb44c(self);
                self->state = BAR_BONUS;
                self->count = 0;
                FUN_001e2990(self->view);
            } else if (self->hasPartner != 0 && self->row == 0) {
                self->row++;
                self->count = 0;
                self->state = BAR_NEXT;
                self->focus[self->player] = -1;
            } else {
                self->state = BAR_END;
                FUN_001e28e0(self->view);
                self->focus[self->player] = -1;
                self->focus[self->partner] = -1;
            }
        }
        if (draw)
            FUN_001e4d64(self->view, row->shown, 0);
        break;
    }
    case BAR_LEVEL_UP: {
        FUN_001fb44c(self);
        RatingChange *row = &self->rows[self->row];
        int count = ++self->count;
        if (count == FUN_00065740(self->params->csv, DAT_002ee830, 1) + 1)
            FUN_001e532c(self->view);
        if (self->count == 60) {
            if (FUN_001fb8d8(row) == FUN_001fb8c4(row)) {
                FUN_001fb538(self, FUN_001fb8c4(row));
            } else {
                self->state = BAR_RUN;
                FUN_001e4d64(self->view, row->shown, 0);
                FUN_001e28e0(self->view);
            }
        }
        break;
    }
    case BAR_NEXT:
        FUN_001fb44c(self);
        if (++self->count == 20) {
            self->state = BAR_NEXT_WAIT;
            self->count = 0;
            RatingChange *row = &self->rows[self->row];
            FUN_001e4c48(self->view, self->partner, row->shown, 0);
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
        self->sound = FUN_001b2af0(DAT_0034179c, 12);
        FUN_001e5050(self->view, row->reasons.data[row->reason]);
        FUN_001e5470(self->view);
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
                FUN_001e5050(self->view, 0);
                FUN_001e28e0(self->view);
            } else {
                self->state = BAR_REASON;
                self->count = 0;
            }
        }
        break;
    case BAR_END:
        FUN_001fb44c(self);
        if (FUN_001fb4ec(self))
            Leave(self);
        break;
    }
    FUN_001f4bfc(self);
    FUN_001f47a4(self);
    FUN_001fb458(self);
}
