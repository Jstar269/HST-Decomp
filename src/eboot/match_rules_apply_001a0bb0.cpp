/* HSTMATCH module=EBOOT.BIN start=0x001a0bb0 end=0x001a0d78 symbol=FUN_001a0bb0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, with SetPrize of char_select_update_001a4c1c.cpp; exact match verified; names and types await human review. */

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
extern Match DAT_00341ccc;
extern int DAT_002e1b48;            /* prize limits */
extern int DAT_002e1b4c;
extern const char DAT_002e1cd4[];   /* "SetNum=%d\n" */
extern const char DAT_002e1ce0[];   /* "GameNum=%d\n" */
int FUN_0016b070(int setIndex);
int FUN_0016b0c0(int gameIndex);
void FUN_0019ee24(const char *, ...);
void FUN_001a444c(RuleScreen *);
int FUN_001a49dc(RuleScreen *, int);
int FUN_001a4a70(RuleScreen *, int);
int FUN_001a4af4(RuleScreen *);
void FUN_001c159c(Match *, int, int, int, int, unsigned, int, int);
}

inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

inline void SetPrize(Match &match, unsigned short prize)
{
    Settings *settings = match.settings;
    settings->prize = Clamp(prize, DAT_002e1b48, DAT_002e1b4c);
}

/* Copies the chosen rules into the match. */
extern "C" void FUN_001a0bb0(RuleScreen *self)
{
    Match *match = &DAT_00341ccc;
    if (FUN_001a4af4(self)) {
        int prize = FUN_001a49dc(self, self->cursor);
        SetPrize(*match, prize);
    } else {
        SetPrize(*match, self->prize);
    }
    FUN_0019ee24(DAT_002e1cd4, FUN_0016b070(self->setIndex));
    FUN_0019ee24(DAT_002e1ce0, FUN_0016b0c0(self->gameIndex));
    int first = FUN_001a4a70(self, 0);
    int second = FUN_001a4a70(self, 1);
    int sets = FUN_0016b070(self->setIndex);
    int games = FUN_0016b0c0(self->gameIndex);
    FUN_001c159c(match, self->unk318, self->unk31c, first, second, self->unk2f4, sets, games);
    FUN_001a444c(self);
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
