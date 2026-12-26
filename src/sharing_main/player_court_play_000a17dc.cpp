/* HSTMATCH module=hstp_trans_main.prx start=0x000a17dc end=0x000a2a0c symbol=FUN_000a17dc lang=c++ data=0x0037ab04 */
/* Reconstruction by an AI agent: port of player_court_play_0009f230.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of a player on the court: takes the buttons, moves the player, keeps partners apart (one jumps over the other
   when they meet), and lets the ball bounce off a player it hits. A player of another console only takes over the
   motion that was sent. */
#pragma inline_depth(8)
#pragma exceptions off
#include "hst/step_input.h"

#define CENTI 0.01f
#define STEP_TIME (1.0f / 30.0f)
#define GRAVITY_STEP 0.032666668f       /* 0.98 / 30 */
#define HIT_DEPTH 0.099999994f          /* metres before and behind the player where the ball hits */
#define HOP_FRAMES 15
#define MOTION_NONE (-1)
#define MOTION_HIT_FRONT 58             /* 58 to 61: the ball hits the player, from the front or from behind */
#define MOTION_HIT_BACK 59
#define MOTION_HIT_FRONT_HARD 60
#define MOTION_HIT_BACK_HARD 61
#define MOTION_JUMP_A 127
#define MOTION_JUMP_B 129
#define HARD_SPEED (100.0f * 1000.0f / 3600.0f)     /* 100 km/h */
#define SHOT_KIND_BODY 13
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }
#define BALL_FLYING 4

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator*(const Vec4 &o) const;
    Vec4 operator*(float s) const;
    Vec4 operator/(float s) const;
    Vec4 operator+(const Vec4 &o) const;
    Vec4 operator-(const Vec4 &o) const;
    Vec4 operator-() const { return Vec4(-x, -y, -z, -w); }
    Vec4 &operator+=(const Vec4 &o);
    Vec4 &operator-=(const Vec4 &o);
    Vec4 &operator*=(const Vec4 &o);
    Vec4 Normalized() const;
    void Normalize();
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    void SetWay(const Vec4 &way, const Vec4 &place);
};

struct Track {
    char pad000[0xf0];
    int motion;             /* 0x0f0 */
    char pad0f4[0x104 - 0xf4];
    float frame;            /* 0x104 */
    char pad108[0x124 - 0x108];
    int lastMotion;         /* 0x124 */
};

struct Model {
    int unk00;
    int body;               /* 0x04 index of the bone in the middle of the body */
    char pad08[0x58 - 8];
    Track *track;           /* 0x58 */
    int Motion() const { return track ? track->motion : MOTION_NONE; }
    int LastMotion() const { return track ? track->lastMotion : MOTION_NONE; }
    float Frame() const { return track ? track->frame : 0.0f; }
};

struct CharaStats {
    char pad00[0x24];
    float standReach;       /* 0x24 in centimetres, like the others */
    float width;            /* 0x28 */
    char pad2c[0x38 - 0x2c];
    float hitWidth;         /* 0x38 in percent */
};

struct Random {
    unsigned seed;
    Random() : seed(1) {}
};

struct Player {
    char pad000[0x3c];
    int state;              /* 0x03c */
    char pad040[0x144 - 0x40];
    int team;               /* 0x144 */
    int slot;               /* 0x148 */
    unsigned char padInput; /* 0x14c always takes the buttons over */
    char pad14d[0x168 - 0x14d];
    Random random;          /* 0x168 */
    char pad16c[0x1b4 - 0x16c];
    unsigned char remote;   /* 0x1b4 */
    char pad1b5[0x2f0 - 0x1b5];
    signed char sentMode;   /* 0x2f0 motion sent by the other console */
    unsigned char sentMotion; /* 0x2f1 */
    char pad2f2[2];
    int sentTick;           /* 0x2f4 */
    char pad2f8[0x460 - 0x2f8];
    unsigned char falling;  /* 0x460 */
    unsigned char hopping;  /* 0x461 over the partner */
    char pad462;
    signed char hopFrames;  /* 0x463 */
    char pad464[0x470 - 0x464];
    Vec4 speed;             /* 0x470 */
    char pad480[0x484 - 0x480];
    int mode;               /* 0x484 */
    char pad488[0x4da - 0x488];
    unsigned char pushed;   /* 0x4da */
    char pad4db[0x550 - 0x4db];
    Mat4 mat;               /* 0x550 r3 is the place */
    Vec4 lastPos;           /* 0x590 */
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
    Vec4 Moved() const { return (mat.r3 - lastPos) * side; }
};

struct Ball {
    char pad000[0x10];
    Vec4 pos;               /* 0x010 */
    Vec4 speed;             /* 0x020 */
    char pad030[0x1d4 - 0x30];
    int bounces;            /* 0x1d4 */
    char pad1d8[0x22c - 0x1d8];
    int state;              /* 0x22c */
    int team;               /* 0x230 */
    int slot;               /* 0x234 */
    char pad238[0x268 - 0x238];
    short unk268;           /* 0x268 */
    Vec4 Pos() const { return pos; }
    Vec4 Speed() const { return speed; }
};

struct Game {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
    char pad80[0x88 - 0x80];
    Ball *ball;             /* 0x88 */
};

struct Rule {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    char pad46[0xac - 0x46];
    int unkac;              /* 0xac */
    bool IsDoubles() const { return !singles; }
};

struct NetPage {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};

struct NetPages {
    char pad00[0x10];
    NetPage **pages;        /* 0x10 */
    int count;              /* 0x14 */
    NetPage *GetSprite(int sprite_index) const;
};

struct NetGame {
    char pad00[0x54];
    NetPages *list;         /* 0x54 */
    bool IsBusy() const { return (list->GetSprite(0)->flags & 3) != 0; }
};

/* Slot record with the motion a player sends. */
struct SentSlot {
    unsigned char used;     /* 0x000 */
    char pad001[0x130 - 1];
    signed char mode;       /* 0x130 */
    unsigned char motion;   /* 0x131 */
    char pad132[2];
    int tick;               /* 0x134 */
};

/* Shot as it is recorded and sent. */
struct ShotRecord {
    Vec4 pos;               /* 0x00 */
    Vec4 speed;             /* 0x10 */
    int spinX;              /* 0x20 */
    int spinY;              /* 0x24 */
    int spinZ;              /* 0x28 */
    Random random;          /* 0x2c */
    char byBody : 1;        /* 0x30 */
    char team : 2;
    char slot : 3;
    short strength : 3;
    char kind : 5;          /* 0x31 */
    char flat : 2;
    char markA : 1;         /* 0x32 */
    char markC : 1;
    char markB : 1;
    short rally : 8;
    short unk34;            /* 0x34 */
    unsigned char unk36;    /* 0x36 */
    unsigned char unk37;    /* 0x37 */
    char pad38[8];
    ShotRecord();
    void Set(const Vec4 &from, const Vec4 &way, short unk34, short team, short slot, int strength, int kind, int rally, int flat,
             const Random &random, int unk37);
};

extern "C" {
extern const char DAT_002d0090[];       /* the same format in sprite.h */
extern const char DAT_002d005c[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0050[];       /* "sprite.h" */
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
void FUN_00097e3c(const char *, ...);
extern NetGame *DAT_003ea8ec;
extern void *DAT_003e1f60;
extern bool DAT_003e19f8;
extern char *DAT_003e1e30;
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern const char DAT_0037aa74[];       /* "pc_locator" */
extern const int DAT_0037a6c4;
extern const float DAT_0037aaf8;        /* 0.2 */
extern const int DAT_0037aafc;          /* 100 */
extern const float DAT_0037ab00;        /* 0.0 */
bool FUN_00100ef4(void *);
SentSlot *FUN_000c8538(char *, int);
void FUN_000b4e20(Player *, int, int);
void FUN_000987e4(Player *);
void FUN_000a69f0(Player *, StepInput *);
void FUN_000a4108(Player *, StepInput *);
Mat4 FUN_00056008(Track *, const char *);
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_000a2a1c(Player *, int);
Mat4 FUN_000957dc(Model *, int);
bool FUN_000b65a8(Player *);
bool FUN_000b6770(Player *);
Vec4 FUN_000959b4(Model *);
void FUN_000b520c(Player *, int);
CharaStats *FUN_000b6e80(Player *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00022540(Vec4 *, const Vec4 *);
void FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000114c0(void *, int, int);
void FUN_00054e7c(Vec4 *, const Vec4 *);
void FUN_000a2a0c(Random *, const Random *);
void FUN_000b42c4(Player *, ShotRecord *);
void FUN_000986c0(Player *, ShotRecord *);
float fabsf(float);
}

inline NetPage *NetPages::GetSprite(int sprite_index) const
{
    if (!(sprite_index >= 0 && sprite_index < count)) {
        FUN_00097e3c(DAT_002d0090, DAT_002d005c, DAT_002d0050, 1019);
        for (;;) {}
    }
    return pages[sprite_index];
}

inline Vec4 Vec4::operator*(const Vec4 &o) const { Vec4 r; FUN_00022478(&r, this, &o); return r; }
inline Vec4 Vec4::operator*(float s) const { Vec4 r; FUN_000224c0(&r, this, s); return r; }
inline Vec4 operator*(float s, const Vec4 &v) { return v * s; }
inline Vec4 Vec4::operator/(float s) const { return *this * (1.0f / s); }
inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022440(&r, this, &o); return r; }
inline Vec4 Vec4::operator-(const Vec4 &o) const { Vec4 r; FUN_0002245c(&r, this, &o); return r; }
inline Vec4 &Vec4::operator+=(const Vec4 &o) { FUN_00022440(this, this, &o); return *this; }
inline Vec4 &Vec4::operator-=(const Vec4 &o) { FUN_0002245c(this, this, &o); return *this; }
inline Vec4 &Vec4::operator*=(const Vec4 &o) { FUN_00022478(this, this, &o); return *this; }
inline void Vec4::Normalize() { FUN_00022540(this, this); w = 0.0f; }

inline float Dot(const Vec4 &a, const Vec4 &b) { return FUN_00022500(&a, &b); }
inline float Length(const Vec4 &v) { return FUN_00022e6c(FUN_00022500(&v, &v)); }
inline void Normalize(Vec4 &out, const Vec4 &v) { FUN_00022540(&out, &v); out.w = 0.0f; }
inline void Cross(Vec4 &out, const Vec4 &a, const Vec4 &b) { FUN_00022520(&out, &a, &b); }
inline float FlatSquare(const Vec4 &v) { return v.x * v.x + v.z * v.z; }
#define IsStill(v) ((v).x == 0.0f && (v).z == 0.0f)
inline float Raise(float v, float lo) { return v < lo ? lo : v; }
inline float Limit(const float &v, const float &hi) { return v > hi ? hi : v; }
inline int Limit(int v, const int &hi) { return hi < v ? hi : v; }
inline float Square(float v) { return v * v; }

inline ShotRecord::ShotRecord() { FUN_000114c0(this, 0, sizeof(ShotRecord)); }

inline void ShotRecord::Set(const Vec4 &from, const Vec4 &way, short a34, short aTeam, short aSlot, int aStrength, int aKind, int aRally,
                            int aFlat, const Random &aRandom, int a37)
{
    byBody = 1;
    FUN_00054e7c(&pos, &from);
    FUN_00054e7c(&speed, &way);
    team = aTeam;
    slot = aSlot;
    strength = aStrength;
    kind = aKind;
    unk34 = a34;
    rally = aRally;
    flat = aFlat;
    markA = 0;
    markC = 0;
    markB = 0;
    spinX = 0;
    spinY = 0;
    spinZ = 0;
    FUN_000a2a0c(&random, &aRandom);
    unk36 = 0;
    unk37 = a37;
}

/* Turns the axes to a flat way; the up axis is kept as well as it goes. */
inline void Mat4::SetWay(const Vec4 &way, const Vec4 &place)
{
    r2 = way;
    r1.Normalize();
    Cross(r0, r1, r2);
    r0.Normalize();
    Cross(r2, r0, r1);
    r3 = place;
}

static inline bool IsRemote(Player *self) { return DAT_003e19f8 && self->remote; }

/* Takes the motion the other console sent; false when nothing new has come. */
static inline bool TakeSentMotion(Player *self)
{
    if (IsRemote(self)) {
        if (DAT_003e1e30) {
            SentSlot *sent = FUN_000c8538(DAT_003e1e30, self->slot);
            if (sent->used && self->sentTick != sent->tick) {
                self->sentMode = sent->mode;
                self->sentMotion = sent->motion;
                self->sentTick = sent->tick;
                return true;
            }
        }
    }
    return false;
}

static inline bool IsNetGameRunning() { return DAT_003ea8ec->IsBusy() && !FUN_00100ef4(DAT_003e1f60); }

extern "C" void FUN_000a17dc(Player *self, const StepInput &input)
{
    StepInput step;
    if (IsNetGameRunning() || self->padInput)
        step = input;
    if (IsRemote(self)) {
        if (TakeSentMotion(self)) {
            self->mode = self->sentMode;
            FUN_000b4e20(self, self->sentMotion, 0);
        }
        FUN_000987e4(self);
        return;
    }
    FUN_000a69f0(self, &step);
    FUN_000a4108(self, &step);
    if (!IsRemote(self)) {
        float radius = 0.26999998f * (100.0f * Length(FUN_00056008(self->model->track, DAT_0037aa74).r0));
        int last = self->model->LastMotion();
        if (!self->falling && (last == MOTION_JUMP_A || last == MOTION_JUMP_B) &&
            (int)self->model->Frame() == 3 - DAT_0037a6c4) {
            self->falling = true;
            self->speed.y = -0.29999998f;
            FUN_000a2a1c(self, 0);
        }
        Player *partner = DAT_003e19f0->players[(self->slot + 2) % 4];
        if (partner) {
            float top = 0.0f;
            Vec4 way = self->mat.r3 - partner->mat.r3;
            if (FlatSquare(way) < 4.0f * (radius * radius)) {
                if (!self->hopping) {
                    if (partner->mat.r3.y == 0.0f && !partner->falling) {
                        Vec4 mine = self->Moved();
                        if (!IsStill(mine)) {
                            Vec4 other = partner->Moved();
                            if (IsStill(other)) {
                                self->hopping = true;
                            } else {
                                mine.Normalize();
                                other.Normalize();
                                Vec4 between = partner->mat.r3 - self->lastPos;
                                between.Normalize();
                                if (Dot(mine, between) >= Dot(other, -between))
                                    self->hopping = true;
                            }
                        }
                        if (self->hopping) {
                            self->speed.y = 0.0f;
                            FUN_000a2a1c(self, 1);
                            if (self->falling)
                                self->falling = false;
                        }
                    }
                }
                if (self->hopFrames >= HOP_FRAMES) {
                    way.y = 0.0f;
                    way.w = 0.0f;
                    Vec4 dir;
                    Normalize(dir, way);
                    self->mat.r3 += dir * 0.049999997f;
                } else if (self->hopping) {
                    if (partner->mat.r3.y != 0.0f || partner->falling)
                        self->hopFrames = 100;
                    else
                        top = FUN_000957dc(partner->model, partner->model->body).r3.y - DAT_0037aaf8;
                } else if (partner->mat.r3.y == 0.0f) {
                    way.y = 0.0f;
                    Vec4 dir;
                    Normalize(dir, way);
                    self->mat.r3 = partner->mat.r3 + dir * radius * 2.01f;
                    self->mat.r3.y = 0.0f;
                    self->mat.r3.w = 1.0f;
                    self->pushed = true;
                }
            }
            if (self->hopping) {
                self->hopFrames = Limit(self->hopFrames + 1, DAT_0037aafc);
                if (self->mat.r3.y > top) {
                    self->mat.r3.y -= 0.19999999f;
                    self->mat.r3.y = Raise(self->mat.r3.y, top);
                } else {
                    self->speed.y += GRAVITY_STEP;
                    self->mat.r3 += self->speed;
                    self->mat.r3.y = Limit(self->mat.r3.y, top);
                }
                if (self->mat.r3.y == top) {
                    self->speed.y = 0.0f;
                    if (top == 0.0f) {
                        self->hopping = false;
                        self->hopFrames = 0;
                        FUN_000a2a1c(self, 2);
                    }
                }
            }
            if (self->state == 5 && !FUN_000b65a8(self) && FUN_000b6770(partner)) {
                Vec4 body = FUN_000959b4(partner->model) * self->side;
                if (FlatSquare(self->mat.r3 - body) < Square(0.19999999f + radius)) {
                    FUN_000b520c(self, MOTION_HIT_BACK_HARD);
                    FUN_000a2a1c(self, 3);
                }
            }
        }
        if (self->falling) {
            self->speed.y += GRAVITY_STEP;
            self->mat.r3 += self->speed;
            self->mat.r3.y = Limit(self->mat.r3.y, DAT_0037ab00);
            if (self->mat.r3.y == 0.0f) {
                self->falling = false;
                self->speed.y = 0.0f;
                FUN_000a2a1c(self, 2);
            }
        }
        if (!(partner && self->hopping) && !self->falling)
            self->mat.r3.y = 0.0f;
    }

    Ball *ball = DAT_003e19f0->ball;
    int motion = self->model->Motion();
    if (motion != MOTION_HIT_FRONT && motion != MOTION_HIT_BACK && motion != MOTION_HIT_FRONT_HARD &&
        motion != MOTION_HIT_BACK_HARD && ball->state == BALL_FLYING && self->slot != ball->slot && ball->bounces < 2) {
        float high = -(CENTI * FUN_000b6e80(self)->standReach);
        float width = CENTI * FUN_000b6e80(self)->width * (CENTI * FUN_000b6e80(self)->hitWidth);
        if (DAT_003e1e84->IsDoubles() && self->team == ball->team)
            width *= 0.6f;
        Vec4 pos = ball->Pos() * self->side;
        pos -= self->mat.r3;
        Vec4 step = STEP_TIME * ball->Speed();
        step *= self->side;
        float speed = Length(step);
        pos -= step;
        for (float t = 0.0f; t < speed;) {
            ASSERT(speed > 0.0f, "speed > 0.0f", 5185)
            t += 0.099999994f;
            t = Limit(t, speed);
            Vec4 hit = pos + step * t / speed;
            if (0.0f >= hit.y && hit.y >= high && fabsf(hit.x) <= width && fabsf(hit.z) <= HIT_DEPTH) {
                Vec4 way = ball->Speed() * self->side;
                float front = 1.0f;
                int hitMotion;
                if (way.z < 0.0f) {
                    way = -way;
                    hitMotion = Length(ball->Speed()) < HARD_SPEED ? MOTION_HIT_FRONT : MOTION_HIT_FRONT_HARD;
                } else {
                    front = -1.0f;
                    hitMotion = Length(ball->Speed()) < HARD_SPEED ? MOTION_HIT_BACK : MOTION_HIT_BACK_HARD;
                }
                way.y = 0.0f;
                if (!IsStill(way)) {
                    way.Normalize();
                    self->mat.SetWay(way, self->mat.r3);
                }
                FUN_000b520c(self, hitMotion);
                Vec4 from = (hit + self->mat.r3) * self->side;
                from.w = 1.0f;
                Vec4 away = 5.0f * front * self->mat.r2 * self->side;
                ShotRecord shot;
                shot.Set(from, away, ball->unk268, self->team, self->slot, 3, SHOT_KIND_BODY, 0, 1, self->random,
                         DAT_003e1e84->unkac);
                FUN_000b42c4(self, &shot);
                FUN_000986c0(self, &shot);
                break;
            }
        }
    }
}
