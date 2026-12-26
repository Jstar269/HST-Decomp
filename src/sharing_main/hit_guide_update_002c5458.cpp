/* HSTMATCH module=hstp_trans_main.prx start=0x002c5458 end=0x002c5f4c symbol=FUN_002c5458 lang=c++ */
/* Reconstruction by an AI agent: port of hit_guide_update_002b5780.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#pragma inline_depth(8)
#include "hst/hit_guide.h"

typedef unsigned char u8;

struct Model;
struct Input;

struct Player {
    char pad000[0x144];
    int side;              /* 0x144 half of the court */
    int slot;              /* 0x148 */
    char pad14c[0x408 - 0x14c];
    u8 serving;            /* 0x408 */
    char pad409[0x444 - 0x409];
    int unk444;            /* 0x444 */
    char pad448[0x484 - 0x448];
    int spin;              /* 0x484 */
    char pad488[0x4a0 - 0x488];
    Vec4 target;           /* 0x4a0 */
    float sideAim;         /* 0x4b0 the parts of the last shot */
    float lengthAim;       /* 0x4b4 */
    float sideError;       /* 0x4b8 */
    float bureMinus;       /* 0x4bc */
    float burePlus;        /* 0x4c0 */
    char pad4c4[0x4cf - 0x4c4];
    u8 back;               /* 0x4cf */
    char pad4d0[0x580 - 0x4d0];
    Vec4 pos;              /* 0x580 */
    Vec4 before;           /* 0x590 */
    Vec4 axis;             /* 0x5a0 */
    char pad5b0[0xc];
    Model *model;          /* 0x5bc */
    Vec4 Axis() const { return axis; }
    Vec4 Target() const { return target; }
    /* How far the player moved in this frame. */
    Vec4 Step() const { return (pos - before) * axis; }
};

struct PathPoint {
    char pad00[0x10];
    Vec4 pos;              /* 0x10 */
};

struct PathVec {
    PathPoint *data;
    unsigned size;
    /* The point, or the last one behind the end. */
    PathPoint &At(unsigned i) { if (i >= size) i = size - 1; return data[i]; }
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;              /* 0x010 */
    char pad020[0x1d4 - 0x20];
    int bounces;           /* 0x1d4 */
    char pad1d8[0x230 - 0x1d8];
    int side;              /* 0x230 */
    int player;            /* 0x234 who hits it */
    char pad238[4];
    int unk23c;            /* 0x23c */
    char pad240[0x268 - 0x240];
    int unk268;            /* 0x268 */
    PathVec path;          /* 0x26c */
    Vec4 Pos() const { return pos; }
};

struct Replay;

struct Game {
    char pad00[0x3c];
    int state;             /* 0x3c */
    char pad40[0x88 - 0x40];
    Ball *ball;            /* 0x88 */
    char pad8c[0x9c - 0x8c];
    Replay *replay;        /* 0x9c */
};

struct Pause {
    char pad00[0x78];
    u8 on;                 /* 0x78 */
};

struct Stage {
    char pad00[0x80];
    Pause *pause;          /* 0x80 */
};

/* The frames in which a swing meets the ball. */
struct Timing {
    char pad000[0x164];
    int frame[2];          /* 0x164 latest and earliest */
};

struct Rule {
    char pad00[0x50];
    int server;            /* 0x50 */
    char pad54[0x90 - 0x54];
    int phase;             /* 0x90 */
};

extern "C" {
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern Stage *DAT_003e95c4;
extern Timing DAT_003ea460;
extern float DAT_003ac350;        /* smallest size of the arrow */
void FUN_0005b3a0(Primitive *);
void FUN_0005b3fc(Primitive *, int);
Player *FUN_00089f84(Game *);
const Vec4 *FUN_0009575c(Model *);
int FUN_0009822c(void);
float FUN_000a9cb0(Player *, const Vec4 *, const Vec4 *, int);
bool FUN_000a9f70(Player *, Ball *);
bool FUN_000ad1f4(Player *, const Vec4 *, const Vec4 *, bool, int, int);
bool FUN_000ae098(Player *, const Vec4 *, const Vec4 *, bool, int, int, int);
Vec4 FUN_000ae658(Player *, Input *, float *power, float *angle);
Vec4 FUN_000aea60(Player *, Input *, const Vec4 &ball, float *power, float *angle);
Vec4 FUN_000aeb0c(Player *, const Vec4 &point, const Vec4 &aim, float sidePush, float lengthPush, int strength, int kind, int direction,
                  bool front, bool special, int ground, bool random, bool record, bool exact);
int FUN_000b6770(Player *);
HitAim *FUN_001231c0(Replay *);
float sqrtf(float);
}

static inline void Subtract(Vec4 *out, const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    Vec4Sub(&r, &a, &b);
    *out = r;
}

static inline float Floor(const float &v, const float &lo)
{
    return v < lo ? lo : v;
}

static inline float Ceil(const float &v, const float &hi)
{
    return v > hi ? hi : v;
}

static inline void Toward(float *x, float *z, const Vec4 &to, const Vec4 &from)
{
    Vec4 way;
    Vec4Sub(&way, &to, &from);
    float vx = way.At(0), vz = way.z;
    float length = sqrtf(way.x * way.x + vz * vz);
    *x = vx / length;
    *z = vz / length;
}

/* One frame of the guide: when it shows, where the ball can be hit, and where it goes with the present aim. */
extern "C" void FUN_002c5458(HitGuide *self)
{
    self->on = 0;
    self->aim.showReach = 0;
    self->aim.showArrow = 0;
    Player *player = FUN_00089f84(DAT_003e19f0);
    if (!player)
        return;
    Ball *ball = DAT_003e19f0->ball;
    if (DAT_003e19f0->state == 4 || DAT_003e19f0->state == 5 || (DAT_003e19f0->state == 7 && !DAT_003e95c4->pause->on)) {
        self->on = 1;
        if (DAT_003e19f0->state == 7) {
            HitAim *aim = FUN_001231c0(DAT_003e19f0->replay);
            if (aim)
                self->aim = *aim;
        } else {
            Vec4 place = ball->Pos() * player->Axis();
            if ((player->serving && ball->side < 0) || (ball->side == (player->side ^ 1) && ball->bounces < 2)) {
                self->aim.showReach = 1;
                if (FUN_000b6770(player))
                    self->aim.back = player->back;
                else
                    self->aim.back = FUN_000a9f70(player, ball);
                self->aim.spin = (short)FUN_000a9cb0(player, &place, &player->pos, 0);
            } else if (ball->player == player->slot && ball->unk23c != 1) {
                self->aim.showReach = 1;
                if (ball->unk268 == 0) {
                    self->aim.back = player->back;
                    self->aim.spin = player->spin;
                }
            }
            if (self->aim.showReach) {
                self->aim.alpha = 0.5f;
                if (ball->player == player->slot)
                    self->aim.alpha = 0.8f;
                else {
                    const Timing *timing = &DAT_003ea460;
                    if (!(timing->frame[0] < self->aim.spin) && !(self->aim.spin < timing->frame[1])
                        && FUN_000ae098(player, &place, &player->pos, self->aim.back, ball->bounces, 0, 10)
                        && !FUN_000ad1f4(player, &place, &player->pos, self->aim.back, 1, 1))
                        self->aim.alpha = 0.8f;
                }
            }
            if (ball->player != player->slot && FUN_0009822c()) {
                if (DAT_003e1e84->server == player->slot && DAT_003e1e84->phase < 2) {
                    float power = 0.0f;
                    float angle = 0.0f;
                    self->aim.target = FUN_000ae658(player, 0, &power, &angle) * player->Axis();
                } else {
                    Vec4 pos = ball->pos;
                    float power = 0.0f;
                    float angle = 0.0f;
                    self->aim.target = FUN_000aea60(player, 0, pos, &power, &angle) * player->Axis();
                }
            }
            if (ball->player != player->slot) {
                if (DAT_003e1e84->server == player->slot && DAT_003e1e84->phase < 2) {
                    self->aim.shiftX = 0.0f;
                    self->aim.shiftZ = 0.0f;
                    self->aim.width = 0.0f;
                    self->aim.left = 0.0f;
                    self->aim.right = 0.0f;
                } else {
                    Vec4 pos = ball->pos;
                    Vec4 aim = Vec4(0.0f, 0.0f, 6.5f * 0.9144f, 1.0f) * player->Axis();
                    FUN_000aeb0c(player, pos, aim, 0.0f, 0.0f, 0, 0, 0,
                                 FUN_000a9f70(player, ball), false, player->unk444, true, true, false);
                    self->aim.shiftX = 0.0f;
                    self->aim.shiftZ = 0.0f;
                    self->aim.width = player->sideError;
                    self->aim.left = -self->aim.width;
                    self->aim.right = self->aim.width;
                }
            } else {
                self->aim.showArrow = 1;
                if (ball->unk268 == 0) {
                    self->aim.target = player->Target() * player->Axis();
                    self->aim.shiftX = player->sideAim;
                    self->aim.shiftZ = player->lengthAim;
                    self->aim.width = player->sideError;
                    self->aim.left = player->bureMinus;
                    self->aim.right = player->burePlus;
                    self->aim.spin = player->spin;
                }
            }
        }
        if (ball->player == player->slot && ball->unk268 == 0) {
            Vec4 offset;
            Subtract(&offset, *FUN_0009575c(player->model), player->Step());
            PathVec *path = &ball->path;
            self->hit = path->At(0).pos - offset;
            self->hit.w = 0.0f;
            if (self->aim.showArrow) {
                int mark = MARK_ARROW;
                if (self->aim.spin > 0)
                    mark = MARK_ARROW_RIGHT;
                else if (self->aim.spin < 0)
                    mark = MARK_ARROW_LEFT;
                Vec4 to = self->aim.target;
                to.x += self->aim.shiftX;
                Vec4 from = self->hit + offset;
                from *= player->Axis();
                float dx, dz;
                Toward(&dx, &dz, to, from);
                Primitive *strip = &self->mark[mark];
                float width = Floor(self->aim.width, DAT_003ac350);
                float right = Floor(self->aim.right, DAT_003ac350);
                float left = Ceil(self->aim.left, -DAT_003ac350);
                for (int i = 0; i < 2; i++) {
                    FUN_0005b3a0(strip);
                    float x = right * dx;
                    float z = right * dz;
                    strip->SetPos(0, x - width, 0.0f, z);
                    strip->SetPos(1, x + width, 0.0f, z);
                    x = left * dx;
                    z = left * dz;
                    strip->SetPos(2, x - width, 0.0f, z);
                    strip->SetPos(3, x + width, 0.0f, z);
                    FUN_0005b3fc(strip, STRIP_VERTICES);
                }
            }
        }
    }
}
