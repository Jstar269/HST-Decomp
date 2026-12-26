/* HSTMATCH module=EBOOT.BIN start=0x0020be58 end=0x0020c360 symbol=FUN_0020be58 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified (Mul takes its second vector by value: that gives the stack copy); names and types await human review. */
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
extern Game *DAT_003386b0;
extern Reach DAT_002ef8d4;
extern float DAT_002ef8dc, DAT_002ef8e0, DAT_002ef8e4;
extern float DAT_0034129c;
void FUN_00022450(Vec4 *out, const Vec4 *a, const Vec4 *b);
int FUN_000a7874(Player *, Hit *, Ball *, const Vec4 *, int, int);
int FUN_000a8080(Player *, const Vec4 *, int);
float FUN_000a82b8(Player *, float);
bool FUN_000a8494(Player *, const Vec4 *);
AIParam *FUN_00215a20(Player *);
AIRow *FUN_00215ab8(Player *);
}

static inline Vec4 Mul(const Vec4 &a, Vec4 b)
{
    Vec4 r;
    FUN_00022450(&r, &a, &b);
    return r;
}
static inline float MaxV(const float &a, float b) { return a > b ? a : b; }

/* Chance (0 to 1) that this player of a pair, and not the partner, goes for the ball. */
extern "C" float FUN_0020be58(Player *self)
{
    Ball *ball = DAT_003386b0->ball;
    Player *partner = DAT_003386b0->player[(self->slot + 2) % 4];
    Player *pair[2];
    pair[0] = self;
    pair[1] = partner;
    if (self->slot > partner->slot) {
        pair[0] = partner;
        pair[1] = self;
    }
    Reach reach = DAT_002ef8d4;
    Hit hit[2];
    for (int i = 0; i < 2; i++) {
        Vec4 target;
        Vec4 pos = Mul(pair[i]->pos, pair[i]->side);
        if (FUN_000a7874(pair[i], &hit[i], ball, &pos, 0, 0)) {
            int sign = hit[i].pos.x * pair[i]->side.x - pair[i]->pos.x < 0.0f ? -1 : 1;
            float reachX = FUN_000a82b8(pair[i], 0.01f * DAT_0034129c);
            float back = (float)sign;
            back *= reachX;
            target = hit[i].pos;
            target.x -= back * pair[i]->side.x;
            reach.v[i] = FUN_000a8080(pair[i], &target, hit[i].frames);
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
    case 3: {
        bool go = false;
        if (pair[reach.v[0] < reach.v[1]] == self)
            go = true;
        int mine = pair[0] != self;
        if (reach.v[mine] >= 15) {
            if (FUN_000a8494(self, &pair[mine]->pos) && !FUN_000a8494(self, &pair[mine ^ 1]->pos))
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
            chance = 0.01f * MaxV(DAT_002ef8dc, FUN_00215ab8(self)->both + FUN_00215a20(self)->both);
        break;
    }
    case 2:
    case 1: {
        int mine = pair[0] == self ? reach.v[0] : reach.v[1];
        if (mine >= 0)
            chance = 1.0f;
        else
            chance = 0.01f * MaxV(DAT_002ef8e0, FUN_00215ab8(self)->one + FUN_00215a20(self)->one);
        break;
    }
    case 0:
        chance = 0.01f * MaxV(DAT_002ef8e4, FUN_00215ab8(self)->none + FUN_00215a20(self)->none);
        if (pair[reach.v[0] >= reach.v[1]] == self)
            chance *= 0.5f;
        break;
    }
    return chance;
}
