/* HSTMATCH module=EBOOT.BIN start=0x001f7b6c end=0x001f7f64 symbol=FUN_001f7b6c lang=c++ */
/* Clone of src/sharing_main/promotion_result_00206198.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/init_rec_001f7b6c.c); exact match verified; names and types await human review. */
/* Work out the promotion result of a finished match: whether the player rises, by level (dani) or by score. */
struct Profile {
    short parts[6];           /* 0x00 */
    char pad0c[0x64 - 0xc];
    unsigned char dani;       /* 0x64 */
    char pad65[0x108 - 0x65];
};

struct Slot {
    char pad00[0x18];
    Profile profile;          /* 0x18 */
};

struct Lobby {
    char pad000[0x138];
    int unk138;               /* 0x138 */
};

struct Manager {
    char pad0000[0x3d4];
    int player;               /* 0x03d4 */
    char pad03d8[0x81ac - 0x3d8];
    bool online;              /* 0x81ac */
    bool promoted;            /* 0x81ad */
    bool byScore;             /* 0x81ae */
    bool forced;              /* 0x81af */
    bool highest;             /* 0x81b0 */
    int level;                /* 0x81b4 */
    int oldLevel;             /* 0x81b8 */
    int score;                /* 0x81bc */
    int oldScore;             /* 0x81c0 */
    bool alone;               /* 0x81c4 */
    bool unk81c5;             /* 0x81c5 */
};

struct Global86c10;

extern "C" {
extern int DAT_0034a678;
extern char DAT_00341c54[];
extern bool DAT_00341d88;
extern bool DAT_00341d89;
extern int DAT_00341d8c;
extern Slot DAT_003417b8[4];
void FUN_0019335c(int *, int *, void *);
int FUN_001fb524(Manager *);
Lobby *FUN_0022cd60(void);
int FUN_0024e2dc(void);
Global86c10 *FUN_0024e064(void);
int FUN_0024e174(Global86c10 *);
int FUN_0024e158(Global86c10 *);
int FUN_0024e1c0(Global86c10 *);
}

extern "C" void FUN_001f7b6c(Manager *self, int perfect)
{
    self->online = false;
    self->promoted = false;
    self->byScore = false;
    self->forced = false;
    self->highest = false;
    self->level = 0;
    self->oldLevel = 0;
    self->score = 0;
    self->oldScore = 0;
    self->alone = false;
    self->unk81c5 = false;
    if (perfect) {
        self->promoted = true;
        self->forced = true;
        self->highest = true;
        self->level = 14;
        self->oldLevel = 0;
    } else if (DAT_0034a678 == 42) {
        int a = 0;
        int b = 0;
        FUN_0019335c(&a, &b, DAT_00341c54);
        bool forced = DAT_00341d88;
        int score = FUN_001fb524(self);
        int oldScore = 0;
        if (FUN_0022cd60() && !FUN_0022cd60()->unk138)
            self->alone = true;
        self->unk81c5 = DAT_00341d89;
        if (!forced)
            oldScore = DAT_00341d8c;
        self->online = true;
        self->byScore = true;
        self->forced = forced;
        if (self->forced)
            self->promoted = true;
        else if (!self->alone && self->unk81c5)
            self->promoted = true;
        else if ((!self->alone || self->unk81c5) && oldScore < score)
            self->promoted = true;
        self->score = score;
        self->oldScore = oldScore;
    } else {
        int kind = FUN_0024e2dc();
        int level = DAT_003417b8[self->player].profile.dani;
        int oldLevel = FUN_0024e174(FUN_0024e064());
        int score = FUN_001fb524(self);
        int oldScore = FUN_0024e158(FUN_0024e064());
        self->forced = !FUN_0024e1c0(FUN_0024e064());
        switch (kind) {
        case 3:
            self->byScore = true;
            if (oldScore < 0)
                self->forced = true;
            if (self->forced || oldScore < score)
                self->promoted = true;
            self->score = score;
            self->oldScore = oldScore;
            break;
        default:
            self->byScore = false;
            if (self->forced || oldLevel < level)
                self->promoted = true;
            self->level = level;
            self->oldLevel = oldLevel;
            if (self->promoted && level == 14)
                self->highest = true;
            break;
        }
    }
}
