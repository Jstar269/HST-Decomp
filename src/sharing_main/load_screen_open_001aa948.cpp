/* HSTMATCH module=hstp_trans_main.prx start=0x001aa948 end=0x001aabec symbol=FUN_001aa948 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */

#define SCENE_CHALLENGE 0x29
#define SCENE_TUTORIAL 0x30
#define SCENE_NONE 0x56
#define FRAME_60HZ 0xbc75c28fu

struct Texture;

struct MatchRow {
    char pad00[0x28];
    bool doubles;           /* 0x28 */
    char pad29[0x33 - 0x29];
    bool hasNpc[2];         /* 0x33 */
    char pad35;
    short costumes[2][2];   /* 0x36 */
    char npcs[2][16];       /* 0x3e */
};

struct LoadScreen {
    char pad000[0x490];
};

extern "C" {
extern const char DAT_003893a0[];
extern const char DAT_003893cc[];
extern const char DAT_003893f0[];
extern const char DAT_003893d4[];
void FUN_001aabec(const char *, ...);
extern void *DAT_003eaac0;
extern unsigned DAT_003daf70;
extern int DAT_003f39a8;            /* scene that is starting */
extern MatchRow DAT_003eb048;       /* match that was set up by hand */
extern const char DAT_00389394[];   /* "Match_000" */
extern const char DAT_003893e4[];   /* "Npc_000_00" */
void *FUN_00000bcc(unsigned size);
char *FUN_000149a8(char *out, const char *text);
MatchRow *FUN_0019f928(const char *name);
void FUN_0019fb6c(Texture **left, Texture **right, MatchRow *row);
void FUN_0019fc7c(Texture **left, Texture **right, MatchRow *row);
int FUN_001a0840(int open);
int FUN_001a0b58(void);
int FUN_001a0bbc(void);
int FUN_001a0bcc(void);
void FUN_001ab280(LoadScreen *self, MatchRow *row, int fromTable, int a, int b, Texture *left, Texture *right);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001aabec(DAT_003893a0, txt, DAT_003893d4, line); for (;;) {} } } while (0)

static inline void SetNpc(MatchRow *row, int side)
{
    row->hasNpc[side] = true;
    FUN_000149a8(row->npcs[side], DAT_003893e4);
    row->costumes[side][0] = 0;
    row->costumes[side][1] = 0;
}

extern "C" void FUN_001aa948(int players)
{
    DAT_003daf70 = FRAME_60HZ;
    Texture *left = 0;
    Texture *right = 0;
    int fromTable = 0;
    MatchRow *row = 0;
    switch (DAT_003f39a8) {
    case SCENE_CHALLENGE:
        if (FUN_001a0b58() == 0) {
            FUN_001a0840(1);
        }
        row = &DAT_003eb048;
        FUN_0019fb6c(&left, &right, row);
        break;
    case SCENE_TUTORIAL:
        if (FUN_001a0bcc() == 0) {
            FUN_001a0bbc();
        }
        row = &DAT_003eb048;
        FUN_0019fc7c(&left, &right, row);
        break;
    case SCENE_NONE:
        break;
    default:
        if (FUN_001a0b58() == 0) {
            FUN_001a0840(1);
        }
        fromTable = 1;
        row = FUN_0019f928(DAT_00389394);
        HST_ASSERT(row, DAT_003893cc, 311);
        break;
    }
    int mode = 0;
    if (fromTable) {
        mode = players;
    }
    switch (mode) {
    case 1:
        row->doubles = false;
        if (left == 0) {
            SetNpc(row, 0);
            FUN_0019fb6c(&left, &right, row);
        }
        break;
    case 2:
        row->doubles = true;
        if (left == 0) {
            SetNpc(row, 0);
        }
        if (right == 0) {
            SetNpc(row, 1);
        }
        if (left == 0 || right == 0) {
            FUN_0019fb6c(&left, &right, row);
        }
        break;
    }
    LoadScreen *self = (LoadScreen *)FUN_00000bcc(sizeof(LoadScreen));
    if (self != 0) {
        FUN_001ab280(self, row, fromTable, 0, 0, left, right);
    }
    HST_ASSERT(DAT_003eaac0, DAT_003893f0, 430);
}
