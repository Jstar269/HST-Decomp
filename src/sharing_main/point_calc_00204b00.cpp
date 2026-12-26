/* HSTMATCH module=hstp_trans_main.prx start=0x00204b00 end=0x00205218 symbol=FUN_00204b00 lang=c++ rodata=0x002d953c helpers=FUN_001fbc18@0x001fbc18-0x001fbc44 */
/* Reconstruction by an AI agent: port of point_calc_001f64d4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern Setup DAT_003eaaf0;
extern int DAT_00396994;
extern const char DAT_00396998[], DAT_003969a0[], DAT_003969a8[], DAT_003969b8[], DAT_003969d0[], DAT_003969dc[],
    DAT_003969e8[], DAT_00396a00[], DAT_00396a14[], DAT_00396a2c[], DAT_00396a40[], DAT_00396a54[], DAT_00396a68[],
    DAT_00396a7c[], DAT_00396a94[], DAT_00396a9c[], DAT_00396aa4[], DAT_00396aac[], DAT_00396ab4[], DAT_00396abc[],
    DAT_00396ac4[], DAT_00396acc[], DAT_00396ad4[], DAT_00396ae0[], DAT_00396aec[], DAT_00396af8[], DAT_00396b00[],
    DAT_00396b08[], DAT_00396b10[], DAT_00396b18[], DAT_00396b20[], DAT_00396b28[], DAT_00396b30[], DAT_00396b38[],
    DAT_00396b40[], DAT_00396b50[];
int FUN_000663b8(CsvReader *, const char *);
float FUN_0006682c(CsvReader *, int, const char *);
int FUN_00066448(CsvReader *, const char *, const char *);
int FUN_000143b0(char *, const char *, ...);
int FUN_0000d644(const char *);
int *FUN_00177d4c(void);
static void FUN_001fbc18(...) {}
}

static inline const Stats &StatsOf(const Stats *stats, int i) { return stats[i]; }

static inline int Clamp(const int &v, const int &lo, int hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline void Add(int &sum, const int &n) { sum += n; }

/* Works out the shop points of a match from what the player and the partner did, the result and the rank of the
   opponents. */
extern "C" void FUN_00204b00(Prize *self, bool debug)
{
    const char *column = DAT_00396998;
    int line;
    int win = 0;
    int row = FUN_000663b8(&self->table, DAT_003969a0);
    int dani = DAT_003eaaf0.slot[self->rival].dani;
    FUN_001fbc18(DAT_003969a8, dani);
    if (self->rivalPartner != -1) {
        FUN_001fbc18(DAT_003969b8, DAT_003eaaf0.slot[self->rivalPartner].dani);
        int other = DAT_003eaaf0.slot[self->rivalPartner].dani;
        if (dani < other)
            dani = other;
    }
    FUN_001fbc18(DAT_003969d0, dani);
    self->daniMax = dani;
    self->rate = FUN_0006682c(&self->table, row + dani, column);
    FUN_001fbc18(DAT_003969dc, self->rate);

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
    FUN_001fbc18(DAT_003969e8, self->moneyOnTheLineNum);
    FUN_001fbc18(DAT_00396a00, self->moneyServeNum);
    FUN_001fbc18(DAT_00396a14, self->moneyReturnNum);
    FUN_001fbc18(DAT_00396a2c, self->moneySmashNum);
    FUN_001fbc18(DAT_00396a40, self->moneyKeepNum);
    FUN_001fbc18(DAT_00396a54, self->moneyBreakNum);
    FUN_001fbc18(DAT_00396a68, self->money0GameNum);
    FUN_001fbc18(DAT_00396a7c, self->moneyDFaultNum);
    FUN_00066448(&self->table, DAT_00396a94, column);
    FUN_00066448(&self->table, DAT_00396a9c, column);
    FUN_00066448(&self->table, DAT_00396aa4, column);
    FUN_00066448(&self->table, DAT_00396aac, column);
    FUN_00066448(&self->table, DAT_00396ab4, column);
    FUN_00066448(&self->table, DAT_00396abc, column);
    FUN_00066448(&self->table, DAT_00396ac4, column);
    FUN_00066448(&self->table, DAT_00396acc, column);
    if (debug)
        line = 2000;
    self->linePoint = line;
    switch (DAT_003eaaf0.tour) {
    case 1:
    case 2:
    case 3:
    case 5:
        switch (self->result) {
        case 0:
            win = FUN_00066448(&self->table, DAT_00396ad4, column);
            break;
        case 1:
            win = FUN_00066448(&self->table, DAT_00396ae0, column);
            break;
        case 2:
            win = FUN_00066448(&self->table, DAT_00396aec, column);
            break;
        case 3:
            win = FUN_00066448(&self->table, DAT_00396af8, column);
            break;
        case 4:
            win = FUN_00066448(&self->table, DAT_00396b00, column);
            break;
        case 5:
            win = FUN_00066448(&self->table, DAT_00396b08, column);
            break;
        }
        break;
    default:
        switch (self->result) {
        case 0:
            win = FUN_00066448(&self->table, DAT_00396b10, column);
            break;
        case 1:
            win = FUN_00066448(&self->table, DAT_00396b18, column);
            break;
        case 2:
            win = FUN_00066448(&self->table, DAT_00396b20, column);
            break;
        case 3:
            win = FUN_00066448(&self->table, DAT_00396b28, column);
            break;
        case 4:
            win = FUN_00066448(&self->table, DAT_00396b30, column);
            break;
        case 5:
            win = FUN_00066448(&self->table, DAT_00396b38, column);
            break;
        }
        break;
    }
    self->winPoint = win;
    FUN_001fbc18(DAT_00396b40, win);
    char text[32];
    FUN_000143b0(text, DAT_00396b50, self->rate * (float)(self->linePoint + self->winPoint));
    self->point = FUN_0000d644(text);
    self->before = *FUN_00177d4c();
    self->after = self->point + *FUN_00177d4c();
    self->after = Clamp(self->after, DAT_00396994, POINT_MAX);
    self->shown = self->before;
}
