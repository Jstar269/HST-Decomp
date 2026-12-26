/* HSTMATCH module=EBOOT.BIN start=0x00098c3c end=0x0009a548 symbol=FUN_00098c3c lang=c++ rodata=0x002bfcec */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Tells a player about an event of the match: a new match or point, a save and its return, the end of a rally. */
#pragma inline_depth(8)
#include "hst/step_input.h"

#define CENTI 0.01f
#define PLAYER_COUNT 4
#define SHUFFLE_COUNT 100           /* numbers thrown away before a generator is used */
#define MOTION_NONE (-1)
#define WAIT_MOTION_COUNT 5
#define START_SIDE (2.25f * 0.9144f)

/* Events */
enum {
    EVENT_OPEN = 0,
    EVENT_START = 4,
    EVENT_STOP_5 = 5,
    EVENT_WAIT = 6,
    EVENT_UPDATE_MODEL = 7,
    EVENT_POINT = 8,
    EVENT_SAVE = 9,
    EVENT_STATE_5 = 10,
    EVENT_SAVE_REPLAY = 11,
    EVENT_RESTORE = 12,
    EVENT_SCENE = 14,
    EVENT_TITLE = 16,
    EVENT_STOP_17 = 17,
    EVENT_CLOSE = 18,
    EVENT_POINT_END = 20,
    EVENT_CLEAR_COLORS = 22,
    EVENT_CHANGE_HAND = 24
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

struct Random {
    unsigned seed;
    unsigned Next() { seed = seed * 0x343fd + 0x269ec3; return seed >> 16 & 0x7fff; }
    float Unit() { return (1.0f / 32768.0f) * (float)Next(); }
    void Shuffle()
    {
        for (int i = 0; i < SHUFFLE_COUNT; i++)
            Next();
    }
};

struct Clip {
    char pad00[8];
    float length;           /* 0x08 */
};

struct Track {
    char pad000[0xf0];
    int motion;             /* 0x0f0 */
    Clip **clip;            /* 0x0f4 */
    float Length() const { return clip ? (*clip)->length : 0.0f; }
};

struct WheelMotion {
    char pad00[0x10];
    float length;           /* 0x10 */
};

/* A part of the model that runs its own motion. */
struct Wheel {
    char pad00[0xa4];
    WheelMotion *motion;    /* 0xa4 */
    char pada8[0xc0 - 0xa8];
    bool running;           /* 0xc0 */
    float Length() const { return motion ? motion->length : 0.0f; }
};

struct Model {
    char pad00[0x50];
    Wheel *wheel;           /* 0x50 */
    char pad54[4];
    Track *track;           /* 0x58 */
    int Motion() const { return track ? track->motion : MOTION_NONE; }
    float Length() const { return track ? track->Length() : 0.0f; }
};

struct CharaRecord {
    char pad00[0x24];
    unsigned char kind;     /* 0x24 */
};

struct Player;

extern "C" {
void FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022518(Vec4 *, const Vec4 *);
void FUN_000224f8(Vec4 *, const Vec4 *, const Vec4 *);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    /* Makes the first two rows fit the third one, the way back. */
    void Straighten(const Vec4 &pos)
    {
        FUN_00022518(&r2, &r2);
        r2.w = 0.0f;
        FUN_000224f8(&r0, &r1, &r2);
        FUN_00022518(&r0, &r0);
        r0.w = 0.0f;
        FUN_000224f8(&r1, &r2, &r0);
        r3 = pos;
    }
};

struct Player {
    char pad000[0x3c];
    int state;              /* 0x03c */
    char pad040[4];
    unsigned event;         /* 0x044 the last one */
    char pad048[0x80 - 0x48];
    StepInput ownInput;     /* 0x080 */
    StepInput *input;       /* 0x140 */
    int team;               /* 0x144 */
    int slot;               /* 0x148 */
    bool automatic;         /* 0x14c */
    char pad14d[3];
    int hand;               /* 0x150 */
    CharaRecord *mod;       /* 0x154 */
    char pad158[0x168 - 0x158];
    Random random;          /* 0x168 */
    Random shared;          /* 0x16c runs alike on all consoles */
    Mat4 savedPlace;        /* 0x170 */
    int savedMotion;        /* 0x1b0 */
    unsigned char remote;   /* 0x1b4 */
    char pad1b5[0x400 - 0x1b5];
    bool serving;           /* 0x400 */
    float serveSide;        /* 0x404 */
    char pad408[0x41c - 0x408];
    int runFrames;          /* 0x41c */
    char pad420[0x428 - 0x420];
    float effortMax;        /* 0x428 */
    float levels[3];        /* 0x42c */
    float effort;           /* 0x438 */
    float effortShown;      /* 0x43c */
    int tired;              /* 0x440 */
    int move;               /* 0x444 */
    char pad448[0x460 - 0x448];
    bool unk460;            /* 0x460 */
    bool unk461;            /* 0x461 */
    bool waving;            /* 0x462 */
    bool unk463;            /* 0x463 */
    char pad464[0x470 - 0x464];
    Vec4 unk470;            /* 0x470 */
    char pad480[0x490 - 0x480];
    int unk490;             /* 0x490 */
    char pad494[0x4d4 - 0x494];
    int unk4d4;             /* 0x4d4 */
    char pad4d8;
    bool walking;           /* 0x4d9 */
    char pad4da[0x4f0 - 0x4da];
    int unk4f0;             /* 0x4f0 */
    char pad4f4[0x4fc - 0x4f4];
    bool wantsRemark;       /* 0x4fc */
    char pad4fd[3];
    int hasWaitMotion;      /* 0x500 */
    int waitMotion;         /* 0x504 */
    char pad508[0x540 - 0x508];
    Vec4 start;             /* 0x540 */
    Mat4 place;             /* 0x550 the last row is the position */
    char pad590[0x5bc - 0x590];
    Model *model;           /* 0x5bc */
    char pad5c0[0x784 - 0x5c0];
    bool unk784;            /* 0x784 */
};

struct Rule {
    char pad00[0x45];
    bool single;            /* 0x45 */
    char pad46[0x50 - 0x46];
    int server;             /* 0x50 */
    char pad54[0x98 - 0x54];
    int lastSlot;           /* 0x98 */
    int lastTeam;           /* 0x9c */
    char pada0[0xd0 - 0xa0];
    int games[2];           /* 0xd0 */
    bool IsDouble() const { return !single; }
};

struct Rally {
    char pad00[0x4c];
    bool special;           /* 0x4c */
};

struct Game {
    char pad00[0x70];
    Player *players[PLAYER_COUNT];  /* 0x70 */
    char pad80[0x9c - 0x80];
    Rally *rally;           /* 0x9c */
    Player *GetPlayer(int i) const { return players[i]; }
};

struct SessionSlot {
    unsigned char used;     /* 0x00 */
    char pad01[6];
};

struct Session {
    char pad000[0x5e];
    SessionSlot slots[PLAYER_COUNT];    /* 0x05e */
    char pad07a[0x198 - 0x7a];
    int own;                /* 0x198 */
};

struct PlayerSlot {
    char pad00[0x7e];
    unsigned char hand;     /* 0x7e */
    char pad7f[0xe0 - 0x7f];
    unsigned char isCom;    /* 0xe0 */
    char pade1[0x120 - 0xe1];
};

extern "C" {
extern bool DAT_003386b8;               /* the match is played over the network */
extern Session *DAT_00338ac4;
extern void *DAT_00338af0;
extern Game *DAT_003386b0;
extern Rule *DAT_00338b44;
extern PlayerSlot DAT_003417b8[];
extern int DAT_00310ff8;
extern float DAT_0033876c;
extern const float DAT_002d4564;
extern const float DAT_002d4568;
extern const float DAT_002d456c;
extern float DAT_002d4570;
extern float DAT_00341324;
extern float DAT_00341328;
extern float DAT_0034132c;
extern float DAT_00341330;
extern float DAT_00341334;
extern float DAT_00341338;
int FUN_000c4a0c(void *, int);
void FUN_00093c30(Model *, const Vec4 *);
void FUN_00093c7c(Model *, const Vec4 *);
void FUN_00091c48(Model *, int);
void FUN_00091d90(Model *, const Vec4 *);
void FUN_0009a548(Player *, int);
void FUN_0009c9d0(Player *, int);
void FUN_0009c1a0(Player *, int);
void FUN_000114c0(void *, int, int);
Clip *FUN_0005787c(Track *, int);
void FUN_0005f110(Wheel *, float);
void FUN_00057bc0(Track *, int, int, float, float, float);
void FUN_000b237c(Player *, int, bool, float, int, bool, float, bool, int, int, float);
void FUN_000935b0(Model *, float);
void FUN_000936d8(Model *);
void FUN_00093654(Model *);
void FUN_00093750(Model *, int, int, float);
void FUN_0009265c(Model *, int);
float FUN_000a31b4(Player *);
bool FUN_000dbae0(Rule *);
bool FUN_000db9f4(Rule *);
bool FUN_000db93c(Rule *);
bool FUN_000db90c(Rule *);
bool FUN_000def0c(Rule *);
bool FUN_000dea20(Rule *, int);
void FUN_000b3b90(Player *, int, int);
void FUN_000c50c4(void *);
Player *FUN_0008882c(Game *);
void FUN_002067c0(Player *);
void FUN_00097520(Player *, CharaRecord *, int);
void FUN_00098870(Player *);
void FUN_0001f20c(Player *, int, int);
}

inline float Percent(const float &v) { return CENTI * v; }
inline float Lerp(const float &a, const float &b, float t) { return a + t * (b - a); }
inline float Raise(const float &v, const float &lo) { return v < lo ? lo : v; }

static inline bool IsRemote(Player *self) { return DAT_003386b8 && self->remote; }

static inline void ClearColors(Player *self)
{
    FUN_00093c30(self->model, &Vec4(0.0f, 0.0f, 0.0f, 0.0f));
    FUN_00093c7c(self->model, &Vec4(0.0f, 0.0f, 0.0f, 0.0f));
}

/* Starts the waiting motion somewhere in its middle. */
static inline void StartWaiting(Player *self)
{
    float length = FUN_0005787c(self->model->track, 227)->length;
    float at = length * self->random.Unit();
    FUN_000b237c(self, 226, true, at, 227, true, at, true, 0, 0, 0.0f);
    Wheel *wheel = self->model->wheel;
    if (wheel) {
        wheel->running = false;
        FUN_0005f110(wheel, wheel->Length());
    }
}

static inline void HideShadow(Player *self) { FUN_00091d90(self->model, &Vec4(-1.0f, -1.0f, -1.0f, -1.0f)); }

static inline void StopMotions(Player *self)
{
    Track *track = self->model->track;
    if (track) {
        for (int i = 0; i < 2; i++)
            FUN_00057bc0(track, i, -1, 0.0f, 0.0f, 0.0f);
    }
}

/* Keeps the place and, for the motions that go on after a stop, the motion. */
static inline void Save(Player *self)
{
    self->shared.Shuffle();
    self->savedPlace = self->place;
    int motion = self->model->Motion();
    if (motion == 60 || motion == 224 || motion == 61 || motion == 225)
        self->savedMotion = motion;
    else
        self->savedMotion = MOTION_NONE;
    FUN_0009265c(self->model, 1);
}

extern "C" int FUN_00098c3c(Player *self, unsigned event)
{
    self->event = event;
    switch (event) {
    case EVENT_OPEN: {
        bool given = false;
        if (DAT_003386b8) {
            const Session *session = DAT_00338ac4;
            int slot = self->slot;
            int own = session->own;
            const SessionSlot &member = session->slots[slot];
            if (member.used && own == slot)
                given = true;
            if (!given) {
                if (own == FUN_000c4a0c(DAT_00338af0, slot))
                    self->remote = 0;
                else
                    self->remote = 1;
            }
        } else if (!self->automatic) {
            given = true;
        }
        if (!given)
            self->input = &self->ownInput;
        ClearColors(self);
        FUN_00091c48(self->model, 0);
        break;
    }
    case EVENT_START: {
        static const int motions[WAIT_MOTION_COUNT] = {204, 207, 218, MOTION_NONE, 213};
        self->shared.Shuffle();
        self->random = self->shared;
        FUN_0009a548(self, 1);
        ClearColors(self);
        FUN_00091c48(self->model, 0);
        self->unk4f0 = 0;
        self->serveSide = START_SIDE;
        self->move = 0;
        self->unk460 = false;
        self->unk461 = false;
        self->waving = false;
        self->unk463 = false;
        self->unk470 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
        self->effortMax = 0.0f;
        FUN_000114c0(self->levels, 0, sizeof(self->levels));
        self->effort = 0.0f;
        self->effortShown = 0.0f;
        self->tired = 0;
        FUN_0009c9d0(self, 1);
        FUN_0009c1a0(self, 1);
        self->start.y = 0.0f;
        self->place.r2 = self->place.r3 - self->start;
        self->place.r3 = self->start;
        self->place.Straighten(self->place.r3);
        self->hasWaitMotion = 1;
        int count = self->mod->kind == 1 ? 5 : 4;
        int pick = (int)((float)count * self->random.Unit());
        if (DAT_00338b44->IsDouble() && self->slot >= 2) {
            int motion = motions[pick];
            if (motion >= 0 && motion == DAT_003386b0->GetPlayer(self->slot - 2)->waitMotion)
                pick = (int)((float)(pick + 1) + (float)(count - 1) * self->random.Unit()) % count;
        }
        self->waitMotion = motions[pick];
        if (self->waitMotion < 0)
            self->hasWaitMotion = 0;
        StartWaiting(self);
        break;
    }
    case EVENT_STOP_5:
        StopMotions(self);
        break;
    case EVENT_WAIT:
        self->shared.Shuffle();
        self->random = self->shared;
        FUN_0009a548(self, 2);
        FUN_0009c9d0(self, 1);
        FUN_000b237c(self, 9, false, 0.0f, 9, false, 0.0f, true, 0, 0, 0.0f);
        FUN_000935b0(self->model, self->model->Length());
        FUN_000936d8(self->model);
        break;
    case EVENT_UPDATE_MODEL:
        FUN_00093654(self->model);
        break;
    case EVENT_TITLE:
        self->shared.Shuffle();
        self->random = self->shared;
        FUN_0009a548(self, 8);
        ClearColors(self);
        FUN_0009c9d0(self, 0);
        FUN_0009c1a0(self, 0);
        self->place.r2 = self->start - self->place.r3;
        self->place.r2.y = 0.0f;
        self->place.Straighten(self->place.r3);
        StartWaiting(self);
        break;
    case EVENT_STOP_17:
        StopMotions(self);
        break;
    case EVENT_POINT:
        if (!IsRemote(self)) {
            if (!FUN_000dbae0(DAT_00338b44)) {
                float rest = 0.0f;
                float drop = FUN_000a31b4(self);
                if (FUN_000db9f4(DAT_00338b44) || (FUN_000db93c(DAT_00338b44) && FUN_000def0c(DAT_00338b44)))
                    rest = DAT_00341334 * Lerp(DAT_002d4564, Percent(DAT_00341338), drop);
                else if (FUN_000db93c(DAT_00338b44))
                    rest = DAT_0034132c * Lerp(DAT_002d4568, Percent(DAT_00341330), drop);
                else if (FUN_000db90c(DAT_00338b44))
                    rest = DAT_00341324 * Lerp(DAT_002d456c, Percent(DAT_00341328), drop);
                self->effort -= rest;
                self->effort = Raise(self->effort, DAT_002d4570);
            }
            if (DAT_00338b44->single && (FUN_000dbae0(DAT_00338b44) || FUN_000db9f4(DAT_00338b44)) &&
                self->slot == DAT_00338b44->server && self->random.Unit() < 1.0f)
                FUN_000b3b90(self, 98, 1);
            if (DAT_00338b44->IsDouble() && FUN_000dbae0(DAT_00338b44) &&
                (self->slot + 2) % PLAYER_COUNT == DAT_00338b44->server)
                FUN_000b3b90(self, 121, 1);
        }
        if (!IsRemote(self)) {
            if (FUN_000db93c(DAT_00338b44))
                self->wantsRemark = true;
            if (FUN_000dea20(DAT_00338b44, self->team)) {
                bool say = false;
                if (DAT_00338b44->single) {
                    if (self->wantsRemark || self->random.Unit() < 0.5f)
                        say = true;
                } else {
                    if (self->slot % 2 == DAT_00338b44->server % 2) {
                        if (self->slot == DAT_00338b44->server && (self->wantsRemark || self->random.Unit() < 0.5f))
                            say = true;
                    } else {
                        int turn = (DAT_00338b44->games[0] + DAT_00338b44->games[1]) % 2;
                        if (turn == self->slot / 2)
                            say = true;
                    }
                }
                if (say)
                    FUN_000b3b90(self, 100, 1);
                self->wantsRemark = false;
            }
        }
        FUN_0009c9d0(self, 0);
        if (self->serving)
            FUN_0009a548(self, 3);
        else
            FUN_0009a548(self, 4);
        FUN_0009265c(self->model, 0);
        self->unk490 = 0;
        break;
    case EVENT_SAVE:
        Save(self);
        break;
    case EVENT_STATE_5:
        FUN_0009a548(self, 5);
        FUN_0009265c(self->model, 0);
        break;
    case EVENT_SAVE_REPLAY:
        Save(self);
        self->walking = false;
        self->unk460 = false;
        self->unk461 = false;
        self->waving = false;
        break;
    case EVENT_RESTORE:
        if (DAT_003386b8 && DAT_00338b44->lastTeam != 0 && DAT_00338b44->lastTeam != 1) {
            FUN_000c50c4(DAT_00338af0);
            break;
        }
        self->random = self->shared;
        self->place = self->savedPlace;
        if (self->savedMotion >= 0)
            FUN_00093750(self->model, 0, self->savedMotion, 0.0f);
        self->unk490 = 0;
        self->runFrames = 0;
        FUN_0009a548(self, 6);
        break;
    case EVENT_SCENE:
        ClearColors(self);
        self->unk4d4 = 0;
        self->runFrames = 0;
        FUN_0009a548(self, 7);
        break;
    case EVENT_POINT_END:
        if (DAT_003386b0->rally->special && self->random.Unit() < 0.5f && FUN_0008882c(DAT_003386b0) == self) {
            if (self->team == DAT_00338b44->lastTeam)
                FUN_000b3b90(self, 101, 1);
            else
                FUN_000b3b90(self, 108, 1);
        }
        if (!IsRemote(self)) {
            const Rule *rule = DAT_00338b44;
            if (rule->IsDouble()) {
            int partner = (self->slot + 2) % PLAYER_COUNT;
            int motion = self->model->Motion();
            if (partner == rule->lastSlot && rule->lastTeam != self->team && motion != 58 && motion != 59 &&
                motion != 60 && motion != 61 && self->random.Unit() < 0.3f && self->state != 7)
                FUN_000b3b90(self, 122, 1);
        }
        }
        if (self->automatic && !self->remote)
            FUN_002067c0(self);
        break;
    case EVENT_CLEAR_COLORS:
        ClearColors(self);
        break;
    case EVENT_CLOSE:
        if (DAT_003386b8) {
            DAT_003386b8 = false;
            FUN_00097520(self, self->mod, self->hand);
            self->unk784 = false;
            DAT_00310ff8 = 0;
            DAT_003386b8 = true;
        }
        DAT_0033876c = 0.0f;
        HideShadow(self);
        ClearColors(self);
        FUN_00098870(self);
        FUN_0001f20c(self, 0, 0);
        FUN_0001f20c(self, 1, 0);
        FUN_0001f20c(self, 2, 0);
        break;
    case EVENT_CHANGE_HAND:
        self->hand = DAT_003417b8[self->slot].hand != 1;
        FUN_00097520(self, self->mod, self->hand);
        FUN_0001f20c(self, 0, 1);
        FUN_0001f20c(self, 1, 1);
        FUN_0001f20c(self, 2, 1);
        break;
    }
    return 0;
}
