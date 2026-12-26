/* HSTMATCH module=EBOOT.BIN start=0x0019d4a0 end=0x0019d6e0 symbol=FUN_0019d4a0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define SCENE_CHALLENGE 0x29
#define SCENE_TUTORIAL 0x30
#define SCENE_NONE 0x56
#define FRAME_60HZ 0xbc75c28fu

struct Texture;

/* One row of the match table. */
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
extern unsigned DAT_00331c30;
extern int DAT_0034a678;            /* scene that is starting */
extern MatchRow DAT_00341d10;       /* match that was set up by hand */
extern const char DAT_002e1b50[];   /* "Match_000" */
extern const char DAT_002e1b5c[];   /* "Npc_000_00" */
void *FUN_00000bcc(unsigned size);
char *FUN_000149a8(char *out, const char *text);
MatchRow *FUN_00193118(const char *name);
void FUN_0019335c(Texture **left, Texture **right, MatchRow *row);
void FUN_0019346c(Texture **left, Texture **right, MatchRow *row);
int FUN_00194030(int open);
int FUN_00194348(void);
int FUN_001943ac(void);
int FUN_001943bc(void);
void FUN_0019dd0c(LoadScreen *self, MatchRow *row, int fromTable, int a, int b, Texture *left, Texture *right);
}

static inline void SetNpc(MatchRow *row, int side)
{
    row->hasNpc[side] = true;
    FUN_000149a8(row->npcs[side], DAT_002e1b5c);
    row->costumes[side][0] = 0;
    row->costumes[side][1] = 0;
}

/* Opens the loading screen of the match that is about to start. */
extern "C" void FUN_0019d4a0(int players)
{
    DAT_00331c30 = FRAME_60HZ;
    Texture *left = 0;
    Texture *right = 0;
    int fromTable = 0;
    MatchRow *row = 0;
    switch (DAT_0034a678) {
    case SCENE_CHALLENGE:
        if (FUN_00194348() == 0) {
            FUN_00194030(1);
        }
        row = &DAT_00341d10;
        FUN_0019335c(&left, &right, row);
        break;
    case SCENE_TUTORIAL:
        if (FUN_001943bc() == 0) {
            FUN_001943ac();
        }
        row = &DAT_00341d10;
        FUN_0019346c(&left, &right, row);
        break;
    case SCENE_NONE:
        break;
    default:
        if (FUN_00194348() == 0) {
            FUN_00194030(1);
        }
        fromTable = 1;
        row = FUN_00193118(DAT_002e1b50);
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
            FUN_0019335c(&left, &right, row);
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
            FUN_0019335c(&left, &right, row);
        }
        break;
    }
    LoadScreen *self = (LoadScreen *)FUN_00000bcc(sizeof(LoadScreen));
    if (self != 0) {
        FUN_0019dd0c(self, row, fromTable, 0, 0, left, right);
    }
}
