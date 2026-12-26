/* HSTMATCH module=EBOOT.BIN start=0x001f64d4 end=0x001f6bec symbol=FUN_001f64d4 lang=c++ rodata=0x002c90a4 helpers=FUN_001ef3f8@0x001ef3f8-0x001ef424 */
/* Reconstruction by an AI agent from the disassembly (names of the counters from its log strings); exact match verified; names and types await human review. */
typedef unsigned char u8;

/* What a player did in the match. */
struct Stats {
    char pad00[0x0c];
    int serves;            /* 0x0c */
    int unk10;
    int doubleFaults;      /* 0x14 */
    char pad18[0x48 - 0x18];
    int line;              /* 0x48 */
    int onTheLine;         /* 0x4c */
    int returns;           /* 0x50 */
    int smashes;           /* 0x54 */
    int loveGames;         /* 0x58 */
};

struct CsvReader {
    char pad00[0x78];
};

struct Prize {
    char pad0000[0x6c];
    Stats stats[4];        /* 0x006c */
    char pad01dc[0x1f0 - 0x1dc];
    int keeps;             /* 0x01f0 */
    int unk1f4;
    int breaks;            /* 0x01f8 */
    char pad01fc[0x3cc - 0x1fc];
    int player;            /* 0x03cc */
    int partner;           /* 0x03d0 */
    int rival;             /* 0x03d4 */
    int rivalPartner;      /* 0x03d8 */
    char pad03dc[0x524 - 0x3dc];
    int result;            /* 0x0524 */
    char pad0528[0x594 - 0x528];
    u8 hasPartner;         /* 0x0594 */
    char pad0595[0x108c - 0x595];
    int winPoint;          /* 0x108c */
    float rate;            /* 0x1090 */
    int linePoint;         /* 0x1094 */
    int point;             /* 0x1098 */
    int before;            /* 0x109c */
    int after;             /* 0x10a0 */
    int shown;             /* 0x10a4 */
    int moneyOnTheLineNum; /* 0x10a8 */
    int moneyServeNum;     /* 0x10ac */
    int moneyReturnNum;    /* 0x10b0 */
    int moneySmashNum;     /* 0x10b4 */
    int moneyKeepNum;      /* 0x10b8 */
    int moneyBreakNum;     /* 0x10bc */
    int money0GameNum;     /* 0x10c0 */
    int moneyDFaultNum;    /* 0x10c4 */
    int daniMax;           /* 0x10c8 */
    CsvReader table;       /* 0x10cc Point_ShopPoint.txt */
};

struct Slot {
    char pad00[0x64];
    u8 dani;               /* 0x64 */
    char pad65[0x120 - 0x65];
};

struct Setup {
    char pad00[0x18];
    Slot slot[4];          /* 0x018 */
    char pad498[0x4c4 - 0x498];
    u8 tour;               /* 0x4c4 */
};

#define POINT_MAX 9999999

extern "C" {
extern Setup DAT_003417b8;
extern int DAT_002ee984;
extern const char DAT_002ee988[], DAT_002ee990[], DAT_002ee998[], DAT_002ee9a8[], DAT_002ee9c0[], DAT_002ee9cc[],
    DAT_002ee9d8[], DAT_002ee9f0[], DAT_002eea04[], DAT_002eea1c[], DAT_002eea30[], DAT_002eea44[], DAT_002eea58[],
    DAT_002eea6c[], DAT_002eea84[], DAT_002eea8c[], DAT_002eea94[], DAT_002eea9c[], DAT_002eeaa4[], DAT_002eeaac[],
    DAT_002eeab4[], DAT_002eeabc[], DAT_002eeac4[], DAT_002eead0[], DAT_002eeadc[], DAT_002eeae8[], DAT_002eeaf0[],
    DAT_002eeaf8[], DAT_002eeb00[], DAT_002eeb08[], DAT_002eeb10[], DAT_002eeb18[], DAT_002eeb20[], DAT_002eeb28[],
    DAT_002eeb30[], DAT_002eeb40[];
int FUN_0006531c(CsvReader *, const char *);
float FUN_000655f8(CsvReader *, int, const char *);
int FUN_000653ac(CsvReader *, const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_0000d62c(const char *);
int *FUN_0016bb88(void);
static void FUN_001ef3f8(...) {}
}

static inline const Stats &StatsOf(const Stats *stats, int i) { return stats[i]; }

static inline int Clamp(const int &v, const int &lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline void Add(int &sum, const int &n) { sum += n; }

/* Works out the shop points of a match from what the player and the partner did, the result and the rank of the
   opponents. */
extern "C" void FUN_001f64d4(Prize *self, bool debug)
{
    const char *column = DAT_002ee988;
    int line;
    int win = 0;
    int row = FUN_0006531c(&self->table, DAT_002ee990);
    int dani = DAT_003417b8.slot[self->rival].dani;
    FUN_001ef3f8(DAT_002ee998, dani);
    if (self->rivalPartner != -1) {
        FUN_001ef3f8(DAT_002ee9a8, DAT_003417b8.slot[self->rivalPartner].dani);
        int other = DAT_003417b8.slot[self->rivalPartner].dani;
        if (dani < other)
            dani = other;
    }
    FUN_001ef3f8(DAT_002ee9c0, dani);
    self->daniMax = dani;
    self->rate = FUN_000655f8(&self->table, row + dani, column);
    FUN_001ef3f8(DAT_002ee9cc, self->rate);

    line = self->stats[self->player].line;
    self->moneyOnTheLineNum = self->stats[self->player].onTheLine;
    self->moneyServeNum = self->stats[self->player].serves;
    self->moneyReturnNum = self->stats[self->player].returns;
    self->moneySmashNum = self->stats[self->player].smashes;
    self->moneyKeepNum = self->keeps;
    self->moneyBreakNum = self->breaks;
    self->money0GameNum = self->stats[self->player].loveGames;
    self->moneyDFaultNum = self->stats[self->player].doubleFaults;
    if (self->hasPartner != 0) {
        line += self->stats[self->partner].line;
        Add(self->moneyOnTheLineNum, StatsOf(self->stats, self->partner).onTheLine);
        Add(self->moneyServeNum, StatsOf(self->stats, self->partner).serves);
        Add(self->moneyReturnNum, StatsOf(self->stats, self->partner).returns);
        Add(self->moneySmashNum, StatsOf(self->stats, self->partner).smashes);
        Add(self->money0GameNum, StatsOf(self->stats, self->partner).loveGames);
        Add(self->moneyDFaultNum, StatsOf(self->stats, self->partner).doubleFaults);
    }
    FUN_001ef3f8(DAT_002ee9d8, self->moneyOnTheLineNum);
    FUN_001ef3f8(DAT_002ee9f0, self->moneyServeNum);
    FUN_001ef3f8(DAT_002eea04, self->moneyReturnNum);
    FUN_001ef3f8(DAT_002eea1c, self->moneySmashNum);
    FUN_001ef3f8(DAT_002eea30, self->moneyKeepNum);
    FUN_001ef3f8(DAT_002eea44, self->moneyBreakNum);
    FUN_001ef3f8(DAT_002eea58, self->money0GameNum);
    FUN_001ef3f8(DAT_002eea6c, self->moneyDFaultNum);
    FUN_000653ac(&self->table, DAT_002eea84, column);
    FUN_000653ac(&self->table, DAT_002eea8c, column);
    FUN_000653ac(&self->table, DAT_002eea94, column);
    FUN_000653ac(&self->table, DAT_002eea9c, column);
    FUN_000653ac(&self->table, DAT_002eeaa4, column);
    FUN_000653ac(&self->table, DAT_002eeaac, column);
    FUN_000653ac(&self->table, DAT_002eeab4, column);
    FUN_000653ac(&self->table, DAT_002eeabc, column);
    if (debug)
        line = 2000;
    self->linePoint = line;
    switch (DAT_003417b8.tour) {
    case 1:
    case 2:
    case 3:
    case 5:
        switch (self->result) {
        case 0:
            win = FUN_000653ac(&self->table, DAT_002eeac4, column);
            break;
        case 1:
            win = FUN_000653ac(&self->table, DAT_002eead0, column);
            break;
        case 2:
            win = FUN_000653ac(&self->table, DAT_002eeadc, column);
            break;
        case 3:
            win = FUN_000653ac(&self->table, DAT_002eeae8, column);
            break;
        case 4:
            win = FUN_000653ac(&self->table, DAT_002eeaf0, column);
            break;
        case 5:
            win = FUN_000653ac(&self->table, DAT_002eeaf8, column);
            break;
        }
        break;
    default:
        switch (self->result) {
        case 0:
            win = FUN_000653ac(&self->table, DAT_002eeb00, column);
            break;
        case 1:
            win = FUN_000653ac(&self->table, DAT_002eeb08, column);
            break;
        case 2:
            win = FUN_000653ac(&self->table, DAT_002eeb10, column);
            break;
        case 3:
            win = FUN_000653ac(&self->table, DAT_002eeb18, column);
            break;
        case 4:
            win = FUN_000653ac(&self->table, DAT_002eeb20, column);
            break;
        case 5:
            win = FUN_000653ac(&self->table, DAT_002eeb28, column);
            break;
        }
        break;
    }
    self->winPoint = win;
    FUN_001ef3f8(DAT_002eeb30, win);
    char text[32];
    FUN_000143b0(text, DAT_002eeb40, self->rate * (float)(self->linePoint + self->winPoint));
    self->point = FUN_0000d62c(text);
    self->before = *FUN_0016bb88();
    self->after = self->point + *FUN_0016bb88();
    self->after = Clamp(self->after, DAT_002ee984, POINT_MAX);
    self->shown = self->before;
}
