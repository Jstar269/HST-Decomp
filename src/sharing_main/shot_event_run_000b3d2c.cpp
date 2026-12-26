/* HSTMATCH module=hstp_trans_main.prx start=0x000b3d2c end=0x000b42c4 symbol=FUN_000b3d2c lang=c++ */
/* Reconstruction by an AI agent: port of shot_event_run_000b0d40.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Plays a recorded shot of a player: takes the shot over into the player, starts the ball with it, lets the rules know,
   requests the sounds of the shot and runs the ball forward by the frames that have passed. */
#pragma inline_depth(8)
#include "hst/chara_player.h"
#include "hst/rule_obj.h"

#define BELOW_NET (-1.00584f)   /* height under which the ball counts as lost behind the net */
#define ROOT_MODE_REPLAY 7      /* the shot history is not written in this mode */
#define PLAYER_STATE_MUTE 7     /* state in which the player makes no sound */
#define SOUND_VOICE_BASE 59     /* first sound of the voices in the shot */
#define SOUND_KIND_5 65         /* extra sound of the shot kind 5 */

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
} __attribute__((aligned(16)));

/* Shot as it is recorded and sent. */
struct ShotEvent {
    Vec4 pos;               /* 0x00 */
    Vec4 vel;               /* 0x10 */
    float spinX;            /* 0x20 */
    float spinY;            /* 0x24 */
    float gravity;          /* 0x28 */
    int spin;               /* 0x2c */
    short unk30a : 6;       /* 0x30 */
    short strength : 3;
    short kind : 5;
    short flat : 2;
    short markA : 1;        /* 0x32 */
    short markC : 1;
    short markB : 1;
    short rally : 8;
    short unk32a : 5;
    char pad34[2];
    signed char voice;      /* 0x36 */
};

/* Point of the course the ball will take. */
struct CoursePoint {
    char pad00[0x10];
    Vec4 pos;               /* 0x10 */
};

struct CourseList {
    CoursePoint *data;
    unsigned size;
    unsigned capacity;
    int count() const { return size; }
    const CoursePoint &at(unsigned i) const
    {
        unsigned k = i;
        if (!(i < size))
            k = size - 1;
        return data[k];
    }
};

struct BallCourse {
    CourseList points;      /* 0x00 */
    CourseList bounces;     /* 0x0c */
};

struct ShotBall {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Step();
    char pad004[0x1d4 - 4];
    int unk1d4;             /* 0x1d4 */
    char pad1d8[0x23c - 0x1d8];
    int kind;               /* 0x23c */
    char pad240[0x26c - 0x240];
    BallCourse course;      /* 0x26c */
    bool IsKind(int k) const { return kind == k; }
    bool IsState(int k) const { return unk1d4 == k; }
};

struct ModelNode {
    char pad00[0x60];
    Vec4 pos;               /* 0x60 */
};

struct ShotModel {
    char pad00[0x64];
    ModelNode *node;        /* 0x64 */
};

struct ShotPlayer {
    char pad000[0x3c];
    int state;              /* 0x3c */
    char pad040[0x144 - 0x40];
    int unk144;             /* 0x144 */
    int slot;               /* 0x148 */
    char pad14c[0x1b4 - 0x14c];
    unsigned char muted;    /* 0x1b4 */
    char pad1b5[0x484 - 0x1b5];
    int rally;              /* 0x484 */
    int rallyShown;         /* 0x488 */
    char pad48c[0x4cf - 0x48c];
    bool flat;              /* 0x4cf */
    char pad4d0[0x4d8 - 0x4d0];
    bool markA;             /* 0x4d8 */
    char pad4d9[0x4e4 - 0x4d9];
    int strength;           /* 0x4e4 */
    int kind;               /* 0x4e8 */
    char pad4ec[0x4fd - 0x4ec];
    bool started;           /* 0x4fd */
    bool withSound;         /* 0x4fe */
    char pad4ff[0x580 - 0x4ff];
    Vec4 aim;               /* 0x580 */
    char pad590[0x10];
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    ShotModel *model;       /* 0x5bc */
};

struct ShotRoot {
    char pad00[0x3c];
    int mode;               /* 0x3c */
    char pad40[0x88 - 0x40];
    ShotBall *ball;         /* 0x88 */
    char pad8c[0x9c - 0x8c];
    void *history;          /* 0x9c */
    char pada0[8];
    void *sound;            /* 0xa8 */
};

extern "C" {
extern ShotRoot *DAT_003e19f0;
extern unsigned char DAT_003e19f8;
extern RuleObj *DAT_003e1e84;
extern char DAT_003eaad8[];

void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
bool FUN_000ae098(ShotPlayer *, const Vec4 &, const Vec4 &, bool, int, int, int);
void FUN_001c657c(void *, float);
void FUN_00091b48(ShotBall *, int, int, const Vec4 &, const Vec4 &, int, int, bool, int *, bool, float, float, float);
bool FUN_000e1f50(RuleObj *, const Vec4 &, int);
void FUN_001c2a10(int);
void FUN_000e0cd0(RuleObj *);
void FUN_000e0cec(RuleObj *);
void FUN_000e0d08(RuleObj *);
void FUN_000e0d58(RuleObj *, int);
void FUN_000e0d24(RuleObj *, int, int);
void FUN_000e0d40(RuleObj *, bool);
void FUN_001228c0(void *, const ShotEvent *, bool, int);
void FUN_001c34e4(void *, int, int, ShotBall *);
int FUN_001bfd3c(void *, int, const Vec4 *, int);
void FUN_001c3d58(void *, int);
int FUN_000b69f4(ShotPlayer *, int, int, bool);
void FUN_000b6da8(ShotPlayer *, int, int);
}

inline Vec4 operator*(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022478(&r, &a, &b); return r; }

inline bool IsMuted(const ShotPlayer *self) { return DAT_003e19f8 && self->muted; }

extern "C" void FUN_000b3d2c(ShotPlayer *self, const ShotEvent *shot, bool withSound, int frames)
{
    self->strength = shot->strength;
    self->kind = shot->kind;
    self->flat = shot->flat;
    self->markA = shot->markA;
    self->rally = shot->rally;
    self->rallyShown = shot->rally;
    Vec4 pos = shot->pos;
    Vec4 vel = shot->vel;
    float spinX = shot->spinX;
    float spinY = shot->spinY;
    float gravity = shot->gravity;
    int spin = shot->spin;
    ShotBall *ball = DAT_003e19f0->ball;
    if (self->kind == 11) {
        Vec4 from = pos * self->side;
        if (!FUN_000ae098(self, from, self->aim, self->flat, ball->unk1d4, self->strength, self->kind))
            FUN_001c657c(DAT_003e19f0->sound, 0.5f);
    }
    bool serve = ball->IsKind(2) && ball->IsState(0);
    FUN_00091b48(ball, self->unk144, self->slot, pos, vel, self->strength, self->kind, self->markA, &spin, withSound, spinX, spinY, gravity);
    if (serve) {
        BallCourse &course = ball->course;
        if (course.bounces.count() > 0) {
            Vec4 p = course.bounces.at(0).pos;
            if (FUN_000e1f50(DAT_003e1e84, p * self->side, 0)) {
                for (int i = 0; i < course.points.count(); i++) {
                    p = course.points.at(i).pos;
                    if (p.z * self->side.z >= 0.0f && p.y < BELOW_NET) {
                        FUN_001c657c(DAT_003e19f0->sound, 0.5f);
                        break;
                    }
                }
            }
        }
    }
    FUN_001c2a10(spin);
    if (shot->markB)
        FUN_000e0cd0(DAT_003e1e84);
    if (self->markA)
        FUN_000e0cec(DAT_003e1e84);
    if (shot->markC)
        FUN_000e0d08(DAT_003e1e84);
    FUN_000e0d58(DAT_003e1e84, self->rally);
    FUN_000e0d24(DAT_003e1e84, self->strength, self->kind);
    FUN_000e0d40(DAT_003e1e84, self->flat);
    if (DAT_003e19f0->mode != ROOT_MODE_REPLAY)
        FUN_001228c0(DAT_003e19f0->history, shot, !DAT_003e1e84->unk5c[0], 0);
    self->started = true;
    self->withSound = withSound;
    FUN_001c34e4(DAT_003e19f0->sound, shot->strength, shot->kind, ball);
    if (withSound) {
        if (shot->voice >= 0) {
            Vec4 at = self->model->node->pos;
            FUN_001bfd3c(DAT_003eaad8, shot->voice + SOUND_VOICE_BASE, &at, 0);
            if (self->kind == 5)
                FUN_001bfd3c(DAT_003eaad8, SOUND_KIND_5, &at, 0);
        }
        FUN_001c3d58(DAT_003e19f0->sound, shot->kind);
        if (!IsMuted(self) && self->state != PLAYER_STATE_MUTE) {
            int sound = FUN_000b69f4(self, self->strength, self->kind, self->markA);
            if (sound != SOUND_NONE)
                FUN_000b6da8(self, sound, 1);
        }
    }
    if (frames > 0) {
        for (int i = 0; i < frames; i++)
            ball->Step();
    }
}
