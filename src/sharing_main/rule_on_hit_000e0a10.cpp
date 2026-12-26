/* HSTMATCH module=hstp_trans_main.prx start=0x000e0a10 end=0x000e0cd0 symbol=FUN_000e0a10 lang=c++ */
/* Reconstruction by an AI agent: port of rule_on_hit_000dc90c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define VEC4_MEMBERWISE_COPY
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

enum { RULE_NO_TEAM = -1, STATE_FREE = 3, SHOT_SERVE_NONE = 2, KIND_FOUR = 4, KINDS = 2 };

struct Player {
    char pad000[0x408];
    unsigned char mayVolley;  /* 0x408 */
    char pad409[0x4e8 - 0x409];
    int shot;                 /* 0x4e8 */
};

struct Ball {
    char pad00[0x20];
    Vec4 velocity;            /* 0x20 metres a second */
};

struct Game {
    char pad00[0x70];
    Player *players[4];       /* 0x70 */
    char pad80[0x88 - 0x80];
    Ball *ball;               /* 0x88 */
};

struct Rule {
    char pad00[0x3c];
    int state;                /* 0x3c */
    char pad40[0x44 - 0x40];
    unsigned char active;     /* 0x44 */
    char pad45[0x5c - 0x45];
    unsigned char over;       /* 0x5c */
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char quick;      /* 0x60 */
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    int unk68;
    int unk6c;
    unsigned char unk70;
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    unsigned char unk75;
    char pad76[0x78 - 0x76];
    int returner;             /* 0x78 */
    int unk7c;
    float serveSpeed;         /* 0x80 kilometres an hour */
    unsigned char unk84;
    unsigned char unk85;
    char pad86[0x90 - 0x86];
    int hits;                 /* 0x90 */
    int lastTeam;             /* 0x94 */
    int lastPlayer;           /* 0x98 */
    int pointTeam;            /* 0x9c */
    char pada0[0xac - 0xa0];
    int bounces;              /* 0xac */
};

struct Kinds {
    char pad00[9];
    signed char kind[KINDS];  /* 0x09 */
};

struct EventList;

extern "C" {
extern Game *DAT_003e19f0;
extern unsigned char DAT_003e19f8;
extern EventList *DAT_003e47a0;
extern Kinds DAT_003eaaf0;
void FUN_001256d8(EventList *, int, int, float);
void FUN_000e0da4(Rule *, int player, int delta);
void FUN_000e166c(Rule *, int player);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
}

static inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }

static inline int AnyFour()
{
    Kinds *kinds = &DAT_003eaaf0;
    for (unsigned i = 0; i < KINDS; i++)
        if (kinds->kind[i] == KIND_FOUR)
            return 1;
    return 0;
}

/* The ball was hit by `player` of `team`: counts the hits of the rally, measures the serve and decides the point
   when the serve is returned before it may be. */
extern "C" void FUN_000e0a10(Rule *self, int team, int player)
{
    if (self->state != STATE_FREE && DAT_003e19f8 && self->active) {
        if (self->lastTeam == team) {
            self->over = 0;
            self->pointTeam = RULE_NO_TEAM;
            self->hits--;
        } else {
            self->over = 0;
            self->pointTeam = RULE_NO_TEAM;
            self->unk5d = 0;
            self->unk5e = 0;
            self->unk5f = 0;
            self->unk84 = 0;
        }
        self->unk85 = 0;
    }
    if (self->over)
        return;
    if (self->hits > 0) {
        if (self->bounces == 0)
            self->returner = self->lastPlayer;
    }
    FUN_000e166c(self, self->lastPlayer);
    self->hits++;
    if (self->hits == 1) {
        FUN_000e0da4(self, player, 1);
        Vec4 velocity = DAT_003e19f0->ball->velocity;
        self->serveSpeed = 3.6f * Length(velocity);
    } else if (self->hits == 2) {
        if (self->bounces == 0) {
            if (self->unk61) {
                int previous = self->lastPlayer;
                self->unk63 = 0;
                FUN_000e0da4(self, previous, -1);
                self->unk5d = 1;
                self->over = 1;
            } else {
                self->over = 1;
                self->unk85 = 1;
                self->pointTeam = team ^ 1;
            }
        } else if (!DAT_003e19f0->players[player]->mayVolley) {
            self->over = 1;
            self->unk85 = 1;
            self->pointTeam = team ^ 1;
        }
    }
    self->lastTeam = team;
    self->lastPlayer = player;
    self->quick = DAT_003e19f0->players[player]->shot == SHOT_SERVE_NONE;
    self->unk61 = 0;
    self->unk63 = 0;
    self->bounces = 0;
    self->unk64 = 0;
    self->unk65 = 0;
    self->unk66 = 0;
    self->unk67 = 0;
    self->unk68 = 3;
    self->unk6c = 13;
    self->unk70 = 0;
    self->unk7c = 0;
    self->unk71 = 0;
    self->unk72 = 0;
    self->unk73 = 0;
    self->unk74 = 0;
    self->unk75 = 0;
    if (AnyFour() && self->quick) {
        self->over = 1;
        self->pointTeam = team ^ 1;
        FUN_001256d8(DAT_003e47a0, 0, 0, 0.0f);
    }
}
