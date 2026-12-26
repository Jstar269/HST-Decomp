/* HSTMATCH module=EBOOT.BIN start=0x001caa90 end=0x001cad08 symbol=FUN_001caa90 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define MIDDLE_FIRST 3
#define MIDDLE_END 6

/* Save data block with the career values. */
struct Career {
    char pad0000[0xab2c];
    int unkab2c;            /* 0xab2c */
    int player;             /* 0xab30 */
    int rival;              /* 0xab34 */
    int partner;            /* 0xab38 */
    int partnerRival;       /* 0xab3c */
    int unkab40;
    int stage;              /* 0xab44 */
    int score;              /* 0xab48 */
    char padab4c[2];
    unsigned char hard;     /* 0xab4e */
};

struct ResultScreen {
    char pad000[0xe8];
    int unk0e8;
    char pad0ec[0xf3 - 0xec];
    unsigned char unk0f3;
    unsigned char unk0f4;
    unsigned char unk0f5;
    char pad0f6[0x124 - 0xf6];
    char name[1];           /* 0x124 */
};

struct Mission;

struct Game {
    char pad0000[0x1324];
    Mission *mission;       /* 0x1324 */
};

extern "C" {
extern Game *DAT_0033b574;
char *FUN_000149a8(char *out, const char *text);
int *FUN_0014c354(Mission *mission, int index);
int *FUN_0014c384(Mission *mission, int index);
void FUN_0014c3ac(Mission *mission, int index, int value);
int FUN_0014c3d8(Mission *mission, int index);
Career *FUN_0022a930(void);
void FUN_0022aae8(int player, int stage, int score, int rival, unsigned char hard);
int FUN_0022ab44(int player, int rival, int kind);
int FUN_0022acf0(int player, int rival, unsigned char hard);
int FUN_0022ad48(int player, int rival, unsigned char hard);
const char *FUN_0022c84c(void);
}

template <class T> static inline const T &Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

static inline bool IsMiddle(int stage)
{
    return stage >= MIDDLE_FIRST && stage < MIDDLE_END;
}

/* Stores the result of the finished match in the career data. */
extern "C" void FUN_001caa90(ResultScreen *self)
{
    int player, rival, partner, partnerRival;
    bool middle = false;
    if (!(FUN_0022a930()->stage < MIDDLE_FIRST) && FUN_0022a930()->stage < MIDDLE_END) {
        middle = true;
    }
    self->unk0f3 = 1;
    self->unk0e8 = FUN_0022a930()->unkab2c;
    FUN_000149a8(self->name, FUN_0022c84c());
    FUN_0022a930();
    player = FUN_0022a930()->player;
    rival = FUN_0022a930()->rival;
    partner = FUN_0022a930()->partner;
    partnerRival = FUN_0022a930()->partnerRival;
    Mission *mission = DAT_0033b574->mission;
    *FUN_0014c354(mission, 0) = middle;
    *FUN_0014c384(mission, 8) = FUN_0014c3d8(mission, 15);
    FUN_0014c3ac(mission, 15, 0);
    int stage = FUN_0022a930()->stage;
    int score = FUN_0022a930()->score;
    unsigned char hard = FUN_0022a930()->hard;
    int best = FUN_0022ab44(player, rival, 0) - 1;
    self->unk0f5 = middle && !IsMiddle(best);
    stage = Max(FUN_0022acf0(player, rival, hard), stage + 1);
    score = Max(FUN_0022ad48(player, rival, hard), score);
    FUN_0022aae8(player, stage, score, rival, hard);
    if (partner >= 0) {
        FUN_0022aae8(partner, stage, score, partnerRival, hard);
    }
}
