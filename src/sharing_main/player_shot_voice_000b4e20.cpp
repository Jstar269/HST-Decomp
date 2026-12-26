/* HSTMATCH module=hstp_trans_main.prx start=0x000b4e20 end=0x000b515c symbol=FUN_000b4e20 lang=c++ */
/* Reconstruction by an AI agent: port of player_shot_voice_000b1e34.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_0037a6cc[];     /* "assertion "%s" failed: file "%s", line %d\n" */
extern const char DAT_0037aed4[];     /* "headIndex >= 0" */
extern const char DAT_0037a704[];     /* "Player.cpp" */
void FUN_00097e3c(const char *, ...);
extern Root *DAT_003e19f0;
extern bool DAT_003e19f8;             /* an online game runs */
extern Session *DAT_003e1e30;
extern void *DAT_003e1f60;            /* voices */
extern float DAT_003ea53c;
extern int DAT_003ea5c4;              /* latest timing that still counts */
extern int DAT_003ea5c8;              /* earliest one */
extern float DAT_003ea654;
Player *FUN_00089f84(Root *root);
bool FUN_000b66a8(Player *player);
Limits *FUN_000b6e80(Player *player);
SessionRow *FUN_000c8538(Session *session, int index);
void FUN_00100810(void *voices, int kind, VoiceBank *bank, int headIndex, unsigned char unk, const Vec4 *pos, int timing, bool strong);
}

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line); for (;;) {} } } while (0)

static inline Player *Owner() { return FUN_00089f84(DAT_003e19f0); }
static inline int Abs(int v) { return v < 0 ? -v : v; }
static inline bool IsLocal(const Player *player) { return DAT_003e19f8 && !player->remote; }

static inline void SendTiming(Player *self, int timing, bool missed)
{
    if (IsLocal(self) && DAT_003e1e30) {
        SessionRow *row = FUN_000c8538(DAT_003e1e30, self->index);
        row->frame = DAT_003e1e30->frame;
        row->timing = timing;
        row->missed = missed;
    }
}

static inline bool NearNet(Player *self, float z)
{
    if (z > DAT_003ea53c * 0.01f * -(FUN_000b6e80(self)->depth * 0.01f) && z < 0.0f)
        return true;
    return false;
}

extern "C" void FUN_000b4e20(Player *self, bool missed, bool forced)
{
    int kind;
    if (forced) {
        kind = 17;
    } else {
        bool smash = FUN_000b66a8(self);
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
        } else if (timing > DAT_003ea5c4 || timing < DAT_003ea5c8)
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
        if (DAT_003e19f0->mode == ROOT_MODE_REPLAY || self->team == Owner()->team || forced) {
            int headIndex = self->body->headIndex;
            HST_ASSERT(headIndex >= 0, DAT_0037aed4, 11883);
            bool strong = (float)self->power / DAT_003ea654 >= 1.0f;
            if (strong)
                strong = !NearNet(self, DAT_003e19f0->ball->z);
            Vec4 pos(0, 0, 0, 0);
            FUN_00100810(DAT_003e1f60, kind, self->body->voices, headIndex, self->unk4cf, &pos, self->timing, strong);
            if (self->unk4e8 != 1 && !forced) {
                self->unk48c = self->timing;
                self->unk490 = -45;
            }
        }
    }
}
