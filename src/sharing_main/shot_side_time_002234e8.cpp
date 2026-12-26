/* HSTMATCH module=hstp_trans_main.prx start=0x002234e8 end=0x00223970 symbol=FUN_002234e8 lang=c++ */
/* Reconstruction by an AI agent: port of shot_side_time_0021465c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/pad_state.h"

extern "C" float sqrtf(float);

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));

struct Model;
struct Ball;

struct Hit {
    int unk00[4];
    Vec4 pos;            /* 0x10 */
};

struct Player {
    char pad000[0x5a0];
    Vec4 dir;            /* 0x5a0 sign of the player's half of the court */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;        /* 0x5bc */
};

struct Game {
    char pad00[0x88];
    Ball *ball;          /* 0x88 */
};

struct Rules {
    char pad00[0x45];
    unsigned char singles; /* 0x45 */
};

struct Pad;

extern "C" {
extern Rules *DAT_003e1e84;
extern Game *DAT_003e19f0;
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
const Vec4 *FUN_0009575c(Model *);
int FUN_000aa268(Player *, Hit *, Ball *, const Vec4 *, int, int);
bool FUN_000a9f70(Player *, Ball *);
Pad *FUN_0001d8c8(Pad *);
void FUN_0001d930(Pad *, int);
void FUN_000aea60(Vec4 *, Player *, const Pad *, const Vec4 *, float *, float *);
void FUN_000aeb0c(Vec4 *, Player *, const Vec4 *, const Vec4 *, float, float, int, int, int, unsigned char, int, int, int, int, int);
}

struct Pad : PadState {
    char pad98[0xa0 - 0x98];
    Vec4 stick[3];       /* 0xa0 the size is that of the local in the stack frame */
    Pad() { FUN_0001d8c8(this); }
    ~Pad() { FUN_0001d930(this, -1); }
};

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_00022478(&r, &a, &b);
    return r;
}

static inline Vec4 &operator+=(Vec4 &a, const Vec4 &b)
{
    FUN_00022440(&a, &a, &b);
    return a;
}

static inline Vec4 &operator-=(Vec4 &a, const Vec4 &b)
{
    FUN_0002245c(&a, &a, &b);
    return a;
}

static inline Vec4 &operator*=(Vec4 &a, const Vec4 &b)
{
    FUN_00022478(&a, &a, &b);
    return a;
}

static inline float Length(float x, float z) { return sqrtf(x * x + z * z); }

/* Widest shot towards one side line: its x at the wanted depth, seen from the place of the hit. */
static inline void Widest(Player *self, const Vec4 &pos, const Vec4 &from, float far, float side, const float &limit,
                          unsigned char smash, Vec4 &shot, Vec4 &goal, Vec4 &out, Vec4 &fall)
{
    Pad pad;
    goal = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    if (from.x / limit > 1.0f) {
        goal.z = side == 0.0f ? 11.887199f : 6.4007998f;
        pad.byte89.st0 = 0;
    } else {
        goal.z = 2.0f;
        pad.byte89.st2 = 0;
    }
    goal.x = limit;
    if (goal.x > 0.0f)
        pad.byte89.st1 = 0;
    else
        pad.byte89.st3 = 0;
    float power = 0.0f;
    float spin = 0.0f;
    FUN_000aea60(&out, self, &pad, &pos, &power, &spin);
    shot = out;
    FUN_000aeb0c(&fall, self, &pos, &shot, power, spin, 0, 0, 0, smash, 0, 0, 0, 0, 0);
    shot += fall;
    shot *= self->dir;
    shot -= from;
    goal -= from;
    if (limit > 0.0f) {
        if (shot.x / shot.z > goal.x / goal.z)
            shot = goal;
    } else {
        if (shot.x / shot.z < goal.x / goal.z)
            shot = goal;
    }
    shot.x *= far / shot.z;
}

/* Place across the court, at the given depth, that splits the angle between the player's two widest shots. */
extern "C" float FUN_002234e8(Player *self, float place, float depth, float side)
{
    Hit hit;
    Vec4 shot[2];
    Ball *ball = DAT_003e19f0->ball;
    if (FUN_000aa268(self, &hit, ball, FUN_0009575c(self->model), 0, 0)) {
        Vec4 pos;
        pos.x = hit.pos.x;
        pos.y = hit.pos.y;
        pos.z = hit.pos.z;
        pos.w = hit.pos.w;
        Vec4 from = pos * self->dir;
        bool smash = FUN_000a9f70(self, ball);
        float far = depth * self->dir.z - from.z;
        float limit[2];
        limit[0] = DAT_003e1e84->singles ? 4.1148f : 5.4863997f;
        limit[1] = -limit[0];
        if (side != 0.0f) {
            side *= self->dir.x;
            if (side > 0.0f)
                limit[1] = -0.1f;
            else
                limit[0] = 0.1f;
        }
        for (unsigned i = 0; i < 2; i++) {
            Vec4 goal, out, fall;
            Widest(self, pos, from, far, side, limit[i], smash, shot[i], goal, out, fall);
        }
        float left = Length(shot[0].x, shot[0].z);
        float right = Length(shot[1].x, shot[1].z);
        float rate = left / (left + right);
        place = shot[0].x + rate * (shot[1].x - shot[0].x);
        place += from.x;
        place *= self->dir.x;
    }
    return place;
}
