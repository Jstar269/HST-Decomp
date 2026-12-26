/* HSTMATCH module=hstp_trans_main.prx start=0x00209128 end=0x002092cc symbol=FUN_00209128 lang=c++ */
/* Clone of src/eboot/unlock_flags_check_001faa10.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#define PLAYER_COUNT 40
#define COURSE_COUNT 15
#define MODE_COUNT 2
#define SCENE_TITLE 42
#define FLAG_FRIENDS 0
#define FLAG_PLAYERS 3
#define FLAG_COURSES 4

struct PlayerSlot {
    unsigned char state;
    char pad01[19];
};

/* Saved settings. */
struct Settings {
    char pad0000[0x1058];
    PlayerSlot players[PLAYER_COUNT]; /* 0x1058 */

    PlayerSlot *Player(int i)
    {
        if (i >= 0 && i < PLAYER_COUNT) {
            return &players[i];
        }
        return 0;
    }
};

struct TitleScreen {
    char pad000[0x521];
    unsigned char unk521;
    char pad522[0x59f - 0x522];
    unsigned char unk59f;
    unsigned char unk5a0;
    unsigned char unk5a1;
    unsigned char unk5a2;
};

extern "C" {
extern int DAT_003f39a8;    /* current scene */
void FUN_00169790(unsigned flag);
int FUN_001699ac(void);
Settings *FUN_00177d4c(void);
int FUN_0023bf04(void);
void *FUN_0025e29c(void);
int FUN_0025e468(void *table, int second, int course, int kind);
int FUN_002bc4e4(int player);
int FUN_002bd2a8(int id);
}

static inline bool AllPlayers(Settings *settings)
{
    bool all = true;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (FUN_002bc4e4(i) != 0) {
            int state = settings->Player(i)->state;
            if ((unsigned)(state - 4) > 1) {
                all = false;
            }
        }
    }
    return all;
}

static inline bool AllCourses()
{
    bool all = true;
    for (int mode = 0; mode < MODE_COUNT; mode++) {
        for (int course = 0; course < COURSE_COUNT; course++) {
            int kind = FUN_002bd2a8(FUN_0025e468(FUN_0025e29c(), mode != 0, course, 3));
            if (kind != 3 && kind != 4 && kind != 5) {
                all = false;
            }
        }
    }
    return all;
}

/* Raises the unlock flags whose conditions are met and shows the notice when one is new. */
extern "C" void FUN_00209128(TitleScreen *self)
{
    Settings *settings = FUN_00177d4c();
    if (DAT_003f39a8 == SCENE_TITLE && self->unk521 == 0 && FUN_0023bf04() >= 3) {
        FUN_00169790(FLAG_FRIENDS);
    }
    if (AllPlayers(settings)) {
        FUN_00169790(FLAG_PLAYERS);
    }
    if (AllCourses()) {
        FUN_00169790(FLAG_COURSES);
    }
    if (FUN_001699ac() != 0) {
        self->unk5a2 = 1;
        self->unk59f = 0;
        self->unk5a0 = 0;
        self->unk5a1 = 0;
    }
}
