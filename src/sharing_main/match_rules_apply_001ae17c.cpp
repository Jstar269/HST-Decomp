/* HSTMATCH module=hstp_trans_main.prx start=0x001ae17c end=0x001ae344 symbol=FUN_001ae17c lang=c++ */
/* Reconstruction by an AI agent: port of match_rules_apply_001a0bb0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

struct Settings {
    char pad0000[0x1038];
    short prize;                /* 0x1038 */
};

struct Match {
    Settings *settings;         /* 0x00 */
    char pad04[0x20 - 4];
    int unk20;                  /* 0x20 */
};

struct RuleScreen {
    char pad000[0x116];
    unsigned short prize;       /* 0x116 */
    char pad118[0x11c - 0x118];
    unsigned char mode;         /* 0x11c */
    char pad11d[0x2c4 - 0x11d];
    int cursor;                 /* 0x2c4 */
    char pad2c8[0x2e4 - 0x2c8];
    int setIndex;               /* 0x2e4 */
    int unk2e8;
    int gameIndex;              /* 0x2ec */
    int unk2f0;
    int unk2f4;
    char pad2f8[0x318 - 0x2f8];
    int unk318;
    int unk31c;
};

extern "C" {
extern Match DAT_003eb004;
extern int DAT_0038938c;            /* prize limits */
extern int DAT_00389390;
extern const char DAT_003895a4[];   /* "SetNum=%d\n" */
extern const char DAT_003895b0[];   /* "GameNum=%d\n" */
int FUN_00177234(int setIndex);
int FUN_00177284(int gameIndex);
void FUN_001aabec(const char *, ...);
void FUN_001b1a18(RuleScreen *);
int FUN_001b1fa8(RuleScreen *, int);
int FUN_001b203c(RuleScreen *, int);
int FUN_001b20c0(RuleScreen *);
void FUN_001cf7b0(Match *, int, int, int, int, unsigned, int, int);
}

inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

inline void SetPrize(Match &match, unsigned short prize)
{
    Settings *settings = match.settings;
    settings->prize = Clamp(prize, DAT_0038938c, DAT_00389390);
}

/* Copies the chosen rules into the match. */
extern "C" void FUN_001ae17c(RuleScreen *self)
{
    Match *match = &DAT_003eb004;
    if (FUN_001b20c0(self)) {
        int prize = FUN_001b1fa8(self, self->cursor);
        SetPrize(*match, prize);
    } else {
        SetPrize(*match, self->prize);
    }
    FUN_001aabec(DAT_003895a4, FUN_00177234(self->setIndex));
    FUN_001aabec(DAT_003895b0, FUN_00177284(self->gameIndex));
    int first = FUN_001b203c(self, 0);
    int second = FUN_001b203c(self, 1);
    int sets = FUN_00177234(self->setIndex);
    int games = FUN_00177284(self->gameIndex);
    FUN_001cf7b0(match, self->unk318, self->unk31c, first, second, self->unk2f4, sets, games);
    FUN_001b1a18(self);
    switch (self->mode) {
    case 0:
    case 4:
        match->unk20 = 0;
        break;
    default:
        match->unk20 = 1;
        break;
    }
}
