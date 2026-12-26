/* HSTMATCH module=EBOOT.BIN start=0x00210740 end=0x00210f9c symbol=FUN_00210740 lang=c++ rodata=0x002c96f0 */
/* Reconstruction by an AI agent from the disassembly (helpers as in random_spread_00210f9c.cpp); exact match verified; names and types await human review. */
#include "hst/types.h"

struct Vec4 {
    float x, y, z, w;
};

struct Skill {
    char pad00[0xa8];
    short ground;          /* 0xa8 */
    short net;             /* 0xaa */
};

struct Body;

struct Player {
    char pad000[0x144];
    int side;              /* 0x144 */
    char pad148[0x150 - 0x148];
    int hand;              /* 0x150 */
    char pad154[0x580 - 0x154];
    Vec4 pos;              /* 0x580 */
    char pad590[0x5a0 - 0x590];
    float dir;             /* 0x5a0 1 or -1, the direction across the court */
    char pad5a4[0x5bc - 0x5a4];
    Body *body;            /* 0x5bc */
};

struct Match {
    char pad00[0x70];
    Player *player[2];     /* 0x70 */
};

struct Rules {
    char pad00[0x45];
    u8 singles;            /* 0x45 */
};

#define RAND_SCALE 4.656613e-10f /* about 1 / 2^31 */
#define FLOAT_MAX 3.4028235e38f

extern "C" {
extern Match *DAT_003386b0;
extern Rules *DAT_00338b44;
extern const float DAT_002efa80, DAT_002efa84; /* 0 */
int FUN_0001342c(void);
const Vec4 *FUN_00093838(Body *);
int FUN_000a8494(Player *, const Vec4 *);
float FUN_00210f9c(Player *, float);
float FUN_002111cc(Player *, float, float);
Skill *FUN_00215a20(Player *);
Skill *FUN_00215a58(Player *);
}

static inline float Max(const float &a, int b)
{
    return a > (float)b ? a : (float)b;
}

static inline float RandRange(float lo, float hi)
{
    return lo + RAND_SCALE * (hi - lo) * (float)(int)(FUN_0001342c() & 0xfffff800);
}

static inline float Clamp(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

/* The place across the court that a shot of kind `aim` goes to, with the spread that the skill of the player leaves. */
extern "C" float FUN_00210740(Player *self, int aim, int turn)
{
    float x = FLOAT_MAX;
    Player *rival = DAT_003386b0->player[self->side ^ 1];
    float dir = self->dir;
    float rivalX = FUN_00093838(rival->body)->x;
    float at = rivalX * dir;
    float own = self->pos.x;
    float half = DAT_00338b44->singles ? 4.1148f : 5.4863997f;
    float skill;
    if (FUN_000a8494(self, &self->pos))
        skill = Max(DAT_002efa80, FUN_00215a58(self)->net + FUN_00215a20(self)->net);
    else
        skill = Max(DAT_002efa84, FUN_00215a58(self)->ground + FUN_00215a20(self)->ground);
    half -= skill * 0.01f;
    int hand = rival->hand;
    switch (aim) {
    case 200: x = FUN_00210f9c(self, 0.0f); break;
    case 201: x = FUN_00210f9c(self, -1.0f); break;
    case 202: x = FUN_00210f9c(self, 1.0f); break;
    case 203: x = at; break;
    case 204: x = FUN_002111cc(self, at, half); break;
    case 205:
        if (hand == 0) {
            half = -half;
            x = RandRange(half, at);
        } else {
            x = RandRange(at, half);
        }
        break;
    case 206:
        if (hand != 0) {
            half = -half;
            x = RandRange(half, at);
        } else {
            x = RandRange(at, half);
        }
        break;
    case 207: x = Clamp(self->pos.x, -half, half); break;
    case 208:
        if (own > 0.0f) {
            half = -half;
            x = RandRange(half, 0.0f);
        } else {
            x = RandRange(0.0f, half);
        }
        break;
    case 209: x = FUN_00210f9c(self, 1.0f); break;
    case 210: x = FUN_00210f9c(self, -1.0f); break;
    case 211: x = FUN_00210f9c(self, 1.0f); break;
    case 212: x = FUN_00210f9c(self, -1.0f); break;
    case 213: x = FUN_00210f9c(self, turn & 1 ? 1.0f : -1.0f); break;
    case 214:
    case 215:
    case 216:
    case 217: x = FUN_00210f9c(self, turn > 1 ? -1.0f : 1.0f); break;
    case 218:
    case 219:
    case 220:
    case 221: x = FUN_00210f9c(self, turn > 1 ? 1.0f : -1.0f); break;
    case 222:
        if (turn & 1)
            x = at;
        else
            x = FUN_002111cc(self, at, half);
        break;
    case 223:
    case 224:
    case 225:
    case 226:
        if (turn > 1)
            x = at;
        else
            x = FUN_002111cc(self, at, half);
        break;
    case 227:
    case 228:
    case 229:
    case 230:
        if (turn > 1)
            x = FUN_002111cc(self, at, half);
        else
            x = at;
        break;
    case 231: x = FUN_00210f9c(self, 1.0f); break;
    case 232: x = FUN_00210f9c(self, 0.0f); break;
    case 233: x = FUN_00210f9c(self, -1.0f); break;
    case 234: x = FUN_00210f9c(self, 1.0f); break;
    case 235: x = FUN_00210f9c(self, 0.0f); break;
    case 236: x = FUN_00210f9c(self, -1.0f); break;
    case 237: x = Clamp(self->pos.x, -half, half); break;
    case 238:
        if (own > 0.0f) {
            half = -half;
            x = RandRange(half, 0.0f);
        } else {
            x = RandRange(0.0f, half);
        }
        break;
    case 239: x = Clamp(self->pos.x, -half, half); break;
    case 240:
        if (own > 0.0f) {
            half = -half;
            x = RandRange(half, 0.0f);
        } else {
            x = RandRange(0.0f, half);
        }
        break;
    case 241: x = FUN_00210f9c(self, 0.0f); break;
    case 242: x = FUN_00210f9c(self, -1.0f); break;
    case 243: x = FUN_00210f9c(self, 1.0f); break;
    case 244: x = FUN_00210f9c(self, 0.0f); break;
    case 245: x = FUN_00210f9c(self, -1.0f); break;
    case 246: x = FUN_00210f9c(self, 1.0f); break;
    case 250: x = FUN_00210f9c(self, at > 0.0f ? -1.0f : 1.0f); break;
    case 251: x = FUN_00210f9c(self, -1.0f); break;
    case 252: x = FUN_00210f9c(self, 1.0f); break;
    case 253: x = FUN_002111cc(self, at, half); break;
    case 254:
    case 255: x = FUN_00210f9c(self, 0.0f); break;
    case 256: x = at; break;
    case 257: x = FUN_002111cc(self, at, half); break;
    }
    return x;
}
