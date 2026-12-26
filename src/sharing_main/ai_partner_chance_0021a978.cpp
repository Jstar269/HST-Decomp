/* HSTMATCH module=hstp_trans_main.prx start=0x0021a978 end=0x0021aed0 symbol=FUN_0021a978 lang=c++ */
/* Reconstruction by an AI agent: port of ai_partner_chance_0020be58.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; }
} __attribute__((aligned(16)));

/* Where and when a player can reach the ball. */
struct Hit { int frames; int unk4[3]; Vec4 pos; };

struct Ball {
    char pad000[0x238];
    int bounces;                        /* 0x238 */
    int unk23c;                         /* 0x23c */
};
struct Player {
    char pad000[0x148];
    int slot;                           /* 0x148 */
    char pad14c[0x580 - 0x14c];
    Vec4 pos;                           /* 0x580 */
    char pad590[0x10];
    Vec4 side;                          /* 0x5a0 */
};
struct Game {
    char pad00[0x70];
    Player *player[4];                  /* 0x70 */
    char pad80[8];
    Ball *ball;                         /* 0x88 */
};
struct AIRow { int unk0; float both; float one; float none; };
struct AIParam {
    char pad000[0x1ec];
    float both;                         /* 0x1ec */
    float one;                          /* 0x1f0 */
    float none;                         /* 0x1f4 */
};
struct Reach { int v[2]; };

enum { OUT_OF_REACH = 0x80000000 };

extern "C" {
extern char DAT_003978bc[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern char DAT_003978fc[]; /* "PlayerAI.cpp" */
extern char DAT_00397ac8[]; /* "player[1]" */
extern char DAT_00397a44[]; /* "false" */
extern Game *DAT_003e19f0;
extern Reach DAT_00397ab4;
extern float DAT_00397abc, DAT_00397ac0, DAT_00397ac4;
extern float DAT_003ea5dc;
void FUN_002164c4(const char *, const char *, const char *, int);
void FUN_00022478(Vec4 *out, const Vec4 *a, const Vec4 *b);
int FUN_000aa268(Player *, Hit *, Ball *, const Vec4 *, int, int);
int FUN_000aaa74(Player *, const Vec4 *, int);
float FUN_000aacac(Player *, float);
bool FUN_000aae88(Player *, const Vec4 *);
AIParam *FUN_002248ac(Player *);
AIRow *FUN_00224a48(Player *);
}

static inline Vec4 Mul(const Vec4 &a, Vec4 b)
{
    Vec4 r;
    FUN_00022478(&r, &a, &b);
    return r;
}
static inline float MaxV(const float &a, float b) { return a > b ? a : b; }

#define AI_ASSERT(c, text, line) \
    if (!(c)) { \
        FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line); \
        for (;;) {} \
    }

/* Chance (0 to 1) that this player of a pair, and not the partner, goes for the ball. */
extern "C" float FUN_0021a978(Player *self)
{
    Ball *ball = DAT_003e19f0->ball;
    Player *partner = DAT_003e19f0->player[(self->slot + 2) % 4];
    Player *pair[2];
    pair[0] = self;
    pair[1] = partner;
    AI_ASSERT(pair[1], DAT_00397ac8, 2289);
    if (self->slot > partner->slot) {
        pair[0] = partner;
        pair[1] = self;
    }
    Reach reach = DAT_00397ab4;
    Hit hit[2];
    for (int i = 0; i < 2; i++) {
        Vec4 target;
        Vec4 pos = Mul(pair[i]->pos, pair[i]->side);
        if (FUN_000aa268(pair[i], &hit[i], ball, &pos, 0, 0)) {
            int sign = hit[i].pos.x * pair[i]->side.x - pair[i]->pos.x < 0.0f ? -1 : 1;
            float reachX = FUN_000aacac(pair[i], 0.01f * DAT_003ea5dc);
            float back = (float)sign;
            back *= reachX;
            target = hit[i].pos;
            target.x -= back * pair[i]->side.x;
            reach.v[i] = FUN_000aaa74(pair[i], &target, hit[i].frames);
        } else {
            reach.v[i] = OUT_OF_REACH;
        }
    }
    int mask = 0;
    if (reach.v[0] >= 0)
        mask |= 1;
    if (reach.v[1] >= 0)
        mask |= 2;
    float chance = 0.0f;
    switch (mask) {
    default:
        AI_ASSERT(false, DAT_00397a44, 2329);
        break;
    case 3: {
        bool go = false;
        if (pair[reach.v[0] < reach.v[1]] == self)
            go = true;
        int mine = pair[0] != self;
        if (reach.v[mine] >= 15) {
            if (FUN_000aae88(self, &pair[mine]->pos) && !FUN_000aae88(self, &pair[mine ^ 1]->pos))
                go = true;
        }
        if (self->pos.x > partner->pos.x) {
            float x = self->side.x * hit[mine].pos.x;
            if (x - self->pos.x > 0.0f && x - partner->pos.x > 0.0f)
                go = true;
        } else {
            float x = self->side.x * hit[mine].pos.x;
            if (x - self->pos.x < 0.0f && x - partner->pos.x < 0.0f)
                go = true;
        }
        if (ball->unk23c == 0 && ball->bounces == 2 && partner->pos.z > self->pos.z)
            go = true;
        if (go)
            chance = 1.0f;
        else
            chance = 0.01f * MaxV(DAT_00397abc, FUN_00224a48(self)->both + FUN_002248ac(self)->both);
        break;
    }
    case 2:
    case 1: {
        int mine = pair[0] == self ? reach.v[0] : reach.v[1];
        if (mine >= 0)
            chance = 1.0f;
        else
            chance = 0.01f * MaxV(DAT_00397ac0, FUN_00224a48(self)->one + FUN_002248ac(self)->one);
        break;
    }
    case 0:
        chance = 0.01f * MaxV(DAT_00397ac4, FUN_00224a48(self)->none + FUN_002248ac(self)->none);
        if (pair[reach.v[0] >= reach.v[1]] == self)
            chance *= 0.5f;
        break;
    }
    return chance;
}
