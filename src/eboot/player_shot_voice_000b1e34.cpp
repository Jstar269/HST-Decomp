/* HSTMATCH module=EBOOT.BIN start=0x000b1e34 end=0x000b2144 symbol=FUN_000b1e34 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Chooses what the character of a player says to a shot from the timing of the hit, tells an online game about it and
   starts the voice when the player is the one on screen. */
#pragma inline_depth(8)

#define ROOT_MODE_REPLAY 7

struct VoiceBank {
    char pad00[0x8c];
    int loaded;             /* 0x8c */
};

struct Body {
    int unk00;
    int headIndex;          /* 0x04 */
    char pad08[0x58 - 0x8];
    VoiceBank *voices;      /* 0x58 */
};

/* Row of a player in the online session. */
struct SessionRow {
    char pad000[0x130];
    signed char timing;     /* 0x130 */
    signed char missed;     /* 0x131 */
    char pad132[2];
    int frame;              /* 0x134 */
};

struct Session {
    char pad000[0x780];
    int frame;              /* 0x780 */
};

struct Ball {
    char pad00[0xc];
    float x, y, z;          /* 0x0c */
};

struct Root {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x88 - 0x40];
    Ball *ball;             /* 0x88 */
};

struct Limits {
    char pad00[0x24];
    float depth;            /* 0x24, percent */
};

struct Player {
    char pad000[0x3c];
    int mode;               /* 0x3c */
    char pad040[0x144 - 0x40];
    int team;               /* 0x144 */
    int index;              /* 0x148 */
    char pad14c[0x1b4 - 0x14c];
    bool remote;            /* 0x1b4 */
    char pad1b5[0x41c - 0x1b5];
    int power;              /* 0x41c */
    char pad420[0x480 - 0x420];
    bool swung;             /* 0x480 */
    int timing;             /* 0x484 */
    int unk488;
    float unk48c;           /* 0x48c */
    int unk490;             /* 0x490 */
    char pad494[0x4ce - 0x494];
    bool missed;            /* 0x4ce */
    unsigned char unk4cf;   /* 0x4cf */
    char pad4d0[0x4e8 - 0x4d0];
    int unk4e8;             /* 0x4e8 */
    char pad4ec[0x5bc - 0x4ec];
    Body *body;             /* 0x5bc */
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

extern "C" {
extern Root *DAT_003386b0;
extern bool DAT_003386b8;             /* an online game runs */
extern Session *DAT_00338af0;
extern void *DAT_00338c20;            /* voices */
extern float DAT_003411fc;
extern int DAT_00341284;              /* latest timing that still counts */
extern int DAT_00341288;              /* earliest one */
extern float DAT_00341314;
Player *FUN_0008882c(Root *root);
bool FUN_000b3490(Player *player);
Limits *FUN_000b3c68(Player *player);
SessionRow *FUN_000c4ba0(Session *session, int index);
void FUN_000fb0d4(void *voices, int kind, VoiceBank *bank, int headIndex, unsigned char unk, const Vec4 *pos, int timing, bool strong);
}

static inline Player *Owner() { return FUN_0008882c(DAT_003386b0); }
static inline int Abs(int v) { return v < 0 ? -v : v; }
static inline bool IsLocal(const Player *player) { return DAT_003386b8 && !player->remote; }

static inline void SendTiming(Player *self, int timing, bool missed)
{
    if (IsLocal(self) && DAT_00338af0) {
        SessionRow *row = FUN_000c4ba0(DAT_00338af0, self->index);
        row->frame = DAT_00338af0->frame;
        row->timing = timing;
        row->missed = missed;
    }
}

static inline bool NearNet(Player *self, float z)
{
    if (z > DAT_003411fc * 0.01f * -(FUN_000b3c68(self)->depth * 0.01f) && z < 0.0f)
        return true;
    return false;
}

extern "C" void FUN_000b1e34(Player *self, bool missed, bool forced)
{
    int kind;
    if (forced) {
        kind = 17;
    } else {
        bool smash = FUN_000b3490(self);
        int timing = self->timing;
        bool exact = Abs(timing) <= 0;
        if (missed)
            kind = 3;
        else if (smash) {
            if (exact)
                kind = 13;
            else if (timing > 0)
                kind = 9;
            else
                kind = 10;
        } else if (timing > DAT_00341284 || timing < DAT_00341288)
            kind = 8;
        else if (exact)
            kind = 0;
        else if (timing >= 8)
            kind = 11;
        else if (timing < -7)
            kind = 12;
        else if (timing > 0)
            kind = 1;
        else
            kind = 2;
    }
    self->swung = true;
    self->missed = missed;
    if (self->mode != ROOT_MODE_REPLAY)
        SendTiming(self, self->timing, missed);
    if (self->body->voices && self->body->voices->loaded) {
        if (DAT_003386b0->mode == ROOT_MODE_REPLAY || self->team == Owner()->team || forced) {
            int headIndex = self->body->headIndex;
            bool strong = (float)self->power / DAT_00341314 >= 1.0f;
            if (strong)
                strong = !NearNet(self, DAT_003386b0->ball->z);
            Vec4 pos(0, 0, 0, 0);
            FUN_000fb0d4(DAT_00338c20, kind, self->body->voices, headIndex, self->unk4cf, &pos, self->timing, strong);
            if (self->unk4e8 != 1 && !forced) {
                self->unk48c = self->timing;
                self->unk490 = -45;
            }
        }
    }
}
