/* HSTMATCH module=hstp_trans_main.prx start=0x001d9064 end=0x001d9310 symbol=FUN_001d9064 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */

#define MIDDLE_FIRST 3
#define MIDDLE_END 6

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
extern const char DAT_00391f58[];
extern const char DAT_003927ac[];
extern const char DAT_00391fac[];
void FUN_001d0468(const char *, ...);
extern Game *DAT_003e48b4;
char *FUN_000149a8(char *out, const char *text);
int *FUN_00157d58(Mission *mission, int index);
int *FUN_00157e10(Mission *mission, int index);
void FUN_00157ec0(Mission *mission, int index, int value);
int FUN_00157eec(Mission *mission, int index);
Career *FUN_00239ea4(void);
void FUN_0023a198(int player, int stage, int score, int rival, unsigned char hard);
int FUN_0023a2b0(int player, int rival, int kind);
int FUN_0023a54c(int player, int rival, unsigned char hard);
int FUN_0023a620(int player, int rival, unsigned char hard);
const char *FUN_0023c320(void);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001d0468(DAT_00391f58, txt, DAT_00391fac, line); for (;;) {} } } while (0)

template <class T> static inline const T &Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

static inline bool IsMiddle(int stage)
{
    return stage >= MIDDLE_FIRST && stage < MIDDLE_END;
}

extern "C" void FUN_001d9064(ResultScreen *self)
{
    int player, rival, partner, partnerRival;
    HST_ASSERT(FUN_0023c320(), DAT_003927ac, 4951);
    bool middle = false;
    if (!(FUN_00239ea4()->stage < MIDDLE_FIRST) && FUN_00239ea4()->stage < MIDDLE_END) {
        middle = true;
    }
    self->unk0f3 = 1;
    self->unk0e8 = FUN_00239ea4()->unkab2c;
    FUN_000149a8(self->name, FUN_0023c320());
    FUN_00239ea4();
    player = FUN_00239ea4()->player;
    rival = FUN_00239ea4()->rival;
    partner = FUN_00239ea4()->partner;
    partnerRival = FUN_00239ea4()->partnerRival;
    Mission *mission = DAT_003e48b4->mission;
    *FUN_00157d58(mission, 0) = middle;
    *FUN_00157e10(mission, 8) = FUN_00157eec(mission, 15);
    FUN_00157ec0(mission, 15, 0);
    int stage = FUN_00239ea4()->stage;
    int score = FUN_00239ea4()->score;
    unsigned char hard = FUN_00239ea4()->hard;
    int best = FUN_0023a2b0(player, rival, 0) - 1;
    self->unk0f5 = middle && !IsMiddle(best);
    stage = Max(FUN_0023a54c(player, rival, hard), stage + 1);
    score = Max(FUN_0023a620(player, rival, hard), score);
    FUN_0023a198(player, stage, score, rival, hard);
    if (partner >= 0) {
        FUN_0023a198(partner, stage, score, partnerRival, hard);
    }
}
