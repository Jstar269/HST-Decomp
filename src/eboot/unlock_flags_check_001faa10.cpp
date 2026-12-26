/* HSTMATCH module=EBOOT.BIN start=0x001faa10 end=0x001fabb4 symbol=FUN_001faa10 lang=c++ */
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
extern int DAT_0034a678;    /* current scene */
void FUN_0015d1e8(unsigned flag);
int FUN_0015d3fc(void);
Settings *FUN_0016bb88(void);
int FUN_0022c484(void);
void *FUN_0024e064(void);
int FUN_0024e230(void *table, int second, int course, int kind);
int FUN_002acd28(int player);
int FUN_002ada80(int id);
}

static inline bool AllPlayers(Settings *settings)
{
    bool all = true;
    for (int i = 0; i < PLAYER_COUNT; i++) {
        if (FUN_002acd28(i) != 0) {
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
            int kind = FUN_002ada80(FUN_0024e230(FUN_0024e064(), mode != 0, course, 3));
            if (kind != 3 && kind != 4 && kind != 5) {
                all = false;
            }
        }
    }
    return all;
}

/* Raises the unlock flags whose conditions are met and shows the notice when one is new. */
extern "C" void FUN_001faa10(TitleScreen *self)
{
    Settings *settings = FUN_0016bb88();
    if (DAT_0034a678 == SCENE_TITLE && self->unk521 == 0 && FUN_0022c484() >= 3) {
        FUN_0015d1e8(FLAG_FRIENDS);
    }
    if (AllPlayers(settings)) {
        FUN_0015d1e8(FLAG_PLAYERS);
    }
    if (AllCourses()) {
        FUN_0015d1e8(FLAG_COURSES);
    }
    if (FUN_0015d3fc() != 0) {
        self->unk5a2 = 1;
        self->unk59f = 0;
        self->unk5a0 = 0;
        self->unk5a1 = 0;
    }
}
