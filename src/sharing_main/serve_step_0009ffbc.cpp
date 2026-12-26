/* HSTMATCH module=hstp_trans_main.prx start=0x0009ffbc end=0x000a14ac symbol=FUN_0009ffbc lang=c++ data=0x0037aac4 rodata=0x002cfd80 */
/* Reconstruction by an AI agent: port of serve_step_0009da90.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of the player who serves: waits for the button, tosses the ball, waits for the stroke, hits or misses the ball,
   and goes back when the ball is caught again. A player of another console only repeats what that console sent. */
#pragma inline_depth(8)
#pragma exceptions off
#include "hst/step_input.h"

#define CENTI 0.01f
#define FRAME_RATE 30.0f
#define RANDOM_MASK 0xfffff800
#define RANDOM_UNIT (1.0f / 2147483648.0f)
#define MOTION_NONE (-1)
#define MOTION_WAIT_HIT 136             /* every motion is followed by the one after it */
#define MOTION_WAIT 138
#define MOTION_BOUNCE 140               /* bounces the ball on the ground while waiting */
#define MOTION_WALK 142
#define MOTION_TOSS 148
#define MOTION_CATCH 150
#define MOTION_SERVE 152
#define MOTION_SERVE_UNDER 154
#define MOTION_MISS 156
#define KEY_THROW 0x40040
#define KEY_BOUNCE 0x10010
#define KEY_BLOCK 0xa00a0
#define THROW_KIND 3
#define ASSERT(ok, text, line)                                    \
    if (!(ok)) {                                                  \
        FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line);     \
        for (;;) {}                                               \
    }

/* Steps of a serve */
enum ServeStep {
    SERVE_START,
    SERVE_WAIT,
    SERVE_UNUSED,
    SERVE_TOSS,
    SERVE_AIM,
    SERVE_MISSED,
    SERVE_CATCH,
    SERVE_CAUGHT,
    SERVE_THROW,
    SERVE_BALL_BACK,
    SERVE_TAKE_BALL,
    SERVE_END
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 operator*(const Vec4 &o) const;
    Vec4 operator+(const Vec4 &o) const;
    Vec4 &operator+=(const Vec4 &o);
} __attribute__((aligned(16)));

struct Clip {
    char pad00[8];
    float length;           /* 0x08 */
};

struct Track {
    char pad000[0xf0];
    int motion;             /* 0x0f0 */
    Clip **clip;            /* 0x0f4 */
    char pad0f8[0x104 - 0xf8];
    float last;             /* 0x104 */
    float frame;            /* 0x108 */
    float Length() const { return clip ? (*clip)->length : 0.0f; }
};

struct Model {
    char pad00[0x58];
    Track *track;           /* 0x58 */
    int Motion() const { return track ? track->motion : MOTION_NONE; }
    float Frame() const { return track ? track->frame : 0.0f; }
    float LastFrame() const { return track ? track->last : 0.0f; }
    float Length() const { return track ? track->Length() : 0.0f; }
    float Rest() const
    {
        float at = LastFrame();
        return Length() - at;
    }
};

struct CharaStats {
    char pad000[0x24];
    float standReach;       /* 0x024 in centimetres, like the others */
    char pad028[0x40 - 0x28];
    float tossHeight;       /* 0x040 */
    char pad044[0x1f0 - 0x44];
    int serveEffort;        /* 0x1f0 */
    char pad1f4[0x204 - 0x1f4];
    int sliceEffort;        /* 0x204 */
    char pad208[0x218 - 0x208];
    int underEffort;        /* 0x218 */
};

struct Random { unsigned seed; };

/* What the player who serves sends to the other consoles, each part with the step it was sent in. */
struct SentStop {
    int tick;
};

struct SentThrow {
    Vec4 pos;               /* 0x00 */
    Vec4 speed;             /* 0x10 */
    int kind;               /* 0x20 */
    int tick;               /* 0x24 */
};

struct SentToss {
    Vec4 pos;               /* 0x00 */
    Vec4 speed;             /* 0x10 */
    int tick;               /* 0x20 */
};

struct SentSlot {
    unsigned char used;     /* 0x00 */
    char pad01[0x74 - 1];
    SentStop stop;          /* 0x74 */
    char pad78[0x80 - 0x78];
    SentThrow back;         /* 0x80 */
    SentToss toss;          /* 0xb0 */
    SentStop miss;          /* 0xe0 */
};

struct SentWorld {
    char pad000[0x780];
    int tick;               /* 0x780 */
};

struct Player {
    char pad000[0x40];
    unsigned step;          /* 0x040 one of ServeStep */
    char pad044[0x148 - 0x44];
    int slot;               /* 0x148 */
    unsigned char padInput; /* 0x14c always takes the buttons over */
    char pad14d[0x168 - 0x14d];
    Random random;          /* 0x168 */
    char pad16c[0x1b4 - 0x16c];
    unsigned char remote;   /* 0x1b4 */
    char pad1b5[0x1c0 - 0x1b5];
    SentSlot sent;          /* 0x1c0 what was taken over last */
    char pad2b0[0x404 - 0x2b0];
    float serveSide;        /* 0x404 */
    char pad408;
    bool throwing;          /* 0x409 */
    char pad40a[2];
    int waitFrames;         /* 0x40c */
    bool automatic;         /* 0x410 */
    bool tossed;            /* 0x411 */
    char pad412[2];
    int tossCall;           /* 0x414 */
    bool unk418;            /* 0x418 */
    bool swinging;          /* 0x419 */
    char pad41a[2];
    int unk41c;             /* 0x41c */
    int unk420;             /* 0x420 */
    int framesLeft;         /* 0x424 */
    char pad428[0x438 - 0x428];
    float effort;           /* 0x438 */
    char pad43c[0x45c - 0x43c];
    int strokeEffort;       /* 0x45c */
    char pad460[0x484 - 0x460];
    int mode;               /* 0x484 */
    char pad488[0x494 - 0x488];
    float aimSide;          /* 0x494 */
    float aimLength;        /* 0x498 */
    char pad49c[0x4a0 - 0x49c];
    Vec4 aim;               /* 0x4a0 */
    char pad4b0[0x4cf - 0x4b0];
    bool front;             /* 0x4cf */
    char pad4d0[0x4d8 - 0x4d0];
    bool unk4d8;            /* 0x4d8 */
    bool unk4d9;            /* 0x4d9 */
    char pad4da[0x4e0 - 0x4da];
    bool unk4e0;            /* 0x4e0 */
    char pad4e1[0x4e4 - 0x4e1];
    int strokeKind;         /* 0x4e4 */
    int strokeStrength;     /* 0x4e8 */
    char pad4ec[0x580 - 0x4ec];
    Vec4 pos;               /* 0x580 */
    char pad590[0x10];
    Vec4 side;              /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    Model *model;           /* 0x5bc */
    char pad5c0[0x7d0 - 0x5c0];
    Vec4 bounceWay;         /* 0x7d0 from the ground to the hand */
    Vec4 catchWay;          /* 0x7e0 */
};

struct CourseBounce {
    int point;              /* 0x00 */
    char pad04[0x20 - 4];
};

/* Array whose index is kept inside the used range. */
template <class T> struct ClampList {
    T *data;
    unsigned size;
    unsigned capacity;
    const T &at(unsigned i) const
    {
        if (!(i < size))
            i = size - 1;
        return data[i];
    }
};

struct BallCourse {
    ClampList<Vec4> points;             /* 0x00 */
    ClampList<CourseBounce> bounces;    /* 0x0c */
    int GetNumBound() const { return bounces.size; }
    const CourseBounce &Bounce(int i) const { return bounces.at(i); }
};

struct Ball {
    char pad000[4];
    int state;              /* 0x004 */
    char pad008[0x10 - 8];
    Vec4 pos;               /* 0x010 */
    Vec4 speed;             /* 0x020 */
    char pad030[0x110 - 0x30];
    float radius;           /* 0x110 */
    char pad114[0x268 - 0x114];
    int point;              /* 0x268 where the ball is on its course */
    BallCourse course;      /* 0x26c */
    Vec4 Pos() const { return pos; }
    float Radius() const { return radius; }
};

struct Game {
    char pad00[0x6c];
    int people;             /* 0x6c */
    char pad70[0x88 - 0x70];
    Ball *ball;             /* 0x88 */
    char pad8c[0x9c - 0x8c];
    void *wheel;            /* 0x9c */
};

struct Rule {
    char pad00[0x58];
    int serveSide;          /* 0x58 */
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

extern "C" {
extern const char DAT_002d0090[];       /* the format below, in sprite.h */
extern const char DAT_002d005c[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0050[];       /* "sprite.h" */
extern const char DAT_0037a6cc[];       /* format of the assertion message */
extern const char DAT_0037a704[];       /* "Player.cpp" */
extern const char DAT_0037a8b8[];       /* "false" */
void FUN_00097e3c(const char *, ...);
extern NetGame *DAT_003ea8ec;
extern void *DAT_003e1f60;
extern bool DAT_003e19f8;
extern SentWorld *DAT_003e1e30;
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
extern void *DAT_003e47a0;
extern int DAT_0037a6c4;
extern float DAT_003ea67c;              /* effort of a serve, in percent */
extern const float DAT_00378884;        /* 2.7 */
extern const float DAT_0037aabc;        /* 0.0 */
extern const float DAT_0037aac0;        /* 0.0 */
bool FUN_00100ef4(void *);
void FUN_001007b8(void *, int);
SentSlot *FUN_000c8538(SentWorld *, int);
bool FUN_000987e4(Player *);
void FUN_000903c8(Ball *, int);
void FUN_000ae3b8(Player *, const Vec4 *, const Vec4 *, int);
void FUN_000ae42c(Player *, const Vec4 *, const Vec4 *);
void FUN_000aab70(Player *);
void FUN_0009c7d4(Player *, int);
void FUN_000a1634(Player *);
bool FUN_001259f4(void *);
int FUN_000a14ac(Player *, const StepInput *);
void FUN_000b53d0(Player *, int, bool, float, int, bool, float, bool, int, int, float);
bool FUN_00095a24(Model *, int);
unsigned FUN_0001342c();
Vec4 FUN_000a1698(Player *);
CharaStats *FUN_000b6e80(Player *);
void FUN_001220cc(void *);
float FUN_000b01d8(Player *, float *, float *, float *, float *, int, int, const Vec4 &);
bool FUN_000aaeb4(Player *, const Vec4 *, const Vec4 *, bool);
Vec4 FUN_000ae658(Player *, const StepInput *, float *, float *);
Vec4 FUN_000ae7c0(Player *, const Vec4 *, const Vec4 *, int, int);
void FUN_000b1558(Player *, const Vec4 *, const Vec4 *, int, int, int, const StepInput *, int);
void FUN_000b4e20(Player *, int, int);
void FUN_000c5cc0(Ball *, const Vec4 *, const Vec4 *, float, float, float, const Random *, float);
void FUN_000a3d98(Player *, StepInput *);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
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
inline Vec4 Vec4::operator+(const Vec4 &o) const { Vec4 r; FUN_00022440(&r, this, &o); return r; }
inline Vec4 &Vec4::operator+=(const Vec4 &o) { FUN_00022440(this, this, &o); return *this; }

inline float Percent(const float &v) { return CENTI * v; }
inline float RandomBetween(float lo, float hi) { return lo + (hi - lo) * RANDOM_UNIT * (float)(int)(FUN_0001342c() & RANDOM_MASK); }

static inline bool IsRemote(Player *self) { return DAT_003e19f8 && self->remote; }
static inline bool IsSender(Player *self) { return DAT_003e19f8 && !self->remote; }
static inline bool IsNetGameRunning() { return DAT_003ea8ec->IsBusy() && !FUN_00100ef4(DAT_003e1f60); }

static inline bool TakeStop(Player *self)
{
    if (IsRemote(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            if (slot->used && self->sent.stop.tick != slot->stop.tick) {
                self->sent.stop = slot->stop;
                return true;
            }
        }
    }
    return false;
}

static inline bool TakeThrow(Player *self)
{
    if (IsRemote(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            if (slot->used && self->sent.back.tick != slot->back.tick) {
                self->sent.back = slot->back;
                return true;
            }
        }
    }
    return false;
}

static inline bool TakeToss(Player *self)
{
    if (IsRemote(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            if (slot->used && self->sent.toss.tick != slot->toss.tick) {
                self->sent.toss = slot->toss;
                return true;
            }
        }
    }
    return false;
}

static inline bool TakeMiss(Player *self)
{
    if (IsRemote(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            if (slot->used && self->sent.miss.tick != slot->miss.tick) {
                self->sent.miss = slot->miss;
                return true;
            }
        }
    }
    return false;
}

static inline void SendStop(Player *self)
{
    if (IsSender(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            slot->stop.tick = DAT_003e1e30->tick;
        }
    }
}

static inline void SendMiss(Player *self)
{
    if (IsSender(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            slot->miss.tick = DAT_003e1e30->tick;
        }
    }
}

static inline void SendToss(Player *self, const Vec4 &pos, const Vec4 &speed)
{
    if (IsSender(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            slot->toss.tick = DAT_003e1e30->tick;
            slot->toss.pos = pos;
            slot->toss.speed = speed;
        }
    }
}

static inline void SendThrow(Player *self, const Vec4 &pos, const Vec4 &speed, int kind)
{
    if (IsSender(self)) {
        if (DAT_003e1e30) {
            SentSlot *slot = FUN_000c8538(DAT_003e1e30, self->slot);
            slot->back.tick = DAT_003e1e30->tick;
            slot->back.pos = pos;
            slot->back.speed = speed;
            slot->back.kind = kind;
        }
    }
}

static inline void Play(Player *self, int motion, int next, float speed)
{
    FUN_000b53d0(self, motion, false, speed, next, false, speed, true, 0, 0, 0.0f);
}

inline float Raise(float v, const float &lo) { return v < lo ? lo : v; }

extern "C" void FUN_0009ffbc(Player *self, const StepInput &input)
{
    StepInput step;
    if (IsNetGameRunning() || self->padInput)
        step = input;
    if (IsRemote(self)) {
        if (TakeStop(self))
            FUN_000903c8(DAT_003e19f0->ball, 1);
        if (TakeThrow(self)) {
            Vec4 pos = self->sent.back.pos;
            Vec4 speed = self->sent.back.speed;
            FUN_000ae3b8(self, &pos, &speed, self->sent.back.kind);
        }
        if (TakeToss(self)) {
            Vec4 pos = self->sent.toss.pos;
            Vec4 speed = self->sent.toss.speed;
            FUN_000ae42c(self, &pos, &speed);
        }
        if (TakeMiss(self))
            FUN_000aab70(self);
        if (FUN_000987e4(self))
            FUN_0009c7d4(self, 4);
        FUN_000a1634(self);
        return;
    }
    Ball *ball = DAT_003e19f0->ball;
again:
    switch (self->step) {
    case SERVE_START:
        self->throwing = false;
        self->waitFrames = 0;
        self->automatic = false;
        self->tossed = false;
        self->tossCall = -1;
        self->unk418 = false;
        self->swinging = false;
        self->unk41c = 0;
        self->unk420 = 0;
        self->strokeEffort = 0;
        self->unk4d8 = false;
        self->unk4d9 = false;
        self->unk4e0 = false;
        FUN_000903c8(DAT_003e19f0->ball, 1);
        SendStop(self);
        self->step = SERVE_WAIT;
    case SERVE_WAIT:
        if (!self->tossed) {
            if (DAT_003e19f8 && DAT_003e19f0->people <= 0)
                self->automatic = true;
            else if (FUN_001259f4(DAT_003e47a0))
                break;
            if (self->automatic || FUN_000a14ac(self, &step) >= 0) {
                self->tossed = true;
                Play(self, MOTION_TOSS, MOTION_TOSS + 1, 0.0f);
                self->serveSide = self->pos.x * (float)DAT_003e1e84->serveSide;
                self->step = SERVE_TOSS;
                if (DAT_003e1f60)
                    FUN_001007b8(DAT_003e1f60, self->tossCall);
                break;
            }
        }
        if (!self->throwing) {
            if ((step.values.unk40 & KEY_THROW) && !(step.values.unk40 & KEY_BLOCK)) {
                self->throwing = true;
                Play(self, MOTION_WAIT_HIT, MOTION_WAIT_HIT + 1, 0.0f);
                self->step = SERVE_THROW;
                break;
            }
        }
        if (self->model->Motion() == MOTION_WAIT || self->model->Motion() == MOTION_WALK ||
            self->model->Motion() == MOTION_BOUNCE) {
            if (self->model->Motion() == MOTION_WALK && !FUN_00095a24(self->model, 0))
                break;
            if ((step.values.unk40 & KEY_BOUNCE) && !(step.values.unk40 & KEY_BLOCK)) {
                float speed = -1.0f;
                if (self->model->Motion() == MOTION_WALK && FUN_00095a24(self->model, 0))
                    speed = 0.0f;
                Play(self, MOTION_WALK, MOTION_WALK + 1, speed);
                self->waitFrames = 0;
                break;
            }
            if (self->model->Motion() == MOTION_BOUNCE && FUN_00095a24(self->model, 0))
                self->waitFrames = 0;
            float limit = RandomBetween(60.0f, 120.0f);
            if ((float)++self->waitFrames >= limit)
                Play(self, MOTION_BOUNCE, MOTION_BOUNCE + 1, -1.0f);
        } else {
            self->waitFrames = 0;
        }
        break;
    case SERVE_TOSS:
        if ((int)self->model->Frame() == 17) {
            Vec4 pos = FUN_000a1698(self);
            Vec4 speed = pos;
            speed.y = 0.985f * -(CENTI * FUN_000b6e80(self)->tossHeight);
            FUN_000ae42c(self, &pos, &speed);
            SendToss(self, pos, speed);
            self->step = SERVE_AIM;
        }
        break;
    case SERVE_AIM: {
        Ball *falling = DAT_003e19f0->ball;
        int now = falling->point;
        const BallCourse &ballInfo = falling->course;
        ASSERT(ballInfo.GetNumBound() > 0, "ballInfo.GetNumBound() > 0", 4597)
        if (now + 4 == ballInfo.Bounce(0).point) {
            FUN_001220cc(DAT_003e19f0->wheel);
            Play(self, MOTION_CATCH, MOTION_CATCH + 1, 0.0f);
            self->step = SERVE_CATCH;
            break;
        }
        if (!self->swinging) {
            bool rising = ball->speed.y < 0.0f;
            float height = ball->pos.y;
            if (height < -(CENTI * FUN_000b6e80(self)->standReach) || !rising) {
                int kind = -1;
                if (self->automatic) {
                    if (!rising) {
                        float a, b, low, high;
                        FUN_000b01d8(self, &a, &b, &low, &high, 0, 1, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
                        if (ball->pos.y >= 0.5f * (low + high))
                            kind = 0;
                    }
                } else {
                    kind = FUN_000a14ac(self, &step);
                }
                if (kind >= 0) {
                    int motion = MOTION_NONE;
                    int next = MOTION_NONE;
                    switch (kind) {
                    default:
                        ASSERT(false, DAT_0037a8b8, 4643)
                    case 0:
                        self->strokeKind = 0;
                        motion = MOTION_SERVE;
                        next = MOTION_SERVE + 1;
                        self->strokeEffort = FUN_000b6e80(self)->serveEffort;
                        break;
                    case 1:
                        self->strokeKind = 1;
                        motion = MOTION_SERVE;
                        next = MOTION_SERVE + 1;
                        self->strokeEffort = FUN_000b6e80(self)->sliceEffort;
                        break;
                    case 2:
                        self->strokeKind = 2;
                        motion = MOTION_SERVE_UNDER;
                        next = MOTION_SERVE_UNDER + 1;
                        self->strokeEffort = FUN_000b6e80(self)->underEffort;
                        break;
                    }
                    self->strokeStrength = 1;
                    self->front = true;
                    self->unk4d8 = false;
                    self->unk4d9 = false;
                    self->unk4e0 = false;
                    Play(self, motion, next, (float)(3 - DAT_0037a6c4));
                    self->swinging = true;
                }
            }
        }
        if (self->swinging && (int)self->model->Frame() == 3) {
            Ball *hit = DAT_003e19f0->ball;
            Vec4 where = hit->Pos();
            Vec4 pos = where * self->side;
            self->mode = 0;
            if (FUN_000aaeb4(self, &pos, &self->pos, self->front)) {
                FUN_0009c7d4(self, 4);
                Vec4 from = hit->Pos();
                self->aimSide = 0.0f;
                self->aimLength = 0.0f;
                self->aim = FUN_000ae658(self, &step, &self->aimSide, &self->aimLength);
                Vec4 to = self->aim;
                Vec4 miss = FUN_000ae7c0(self, &from, &to, self->strokeKind, 1);
                to += miss;
                FUN_000b1558(self, &from, &to, self->strokeKind, self->strokeStrength, self->mode, &step, 0);
                float rate = FRAME_RATE * Percent(DAT_003ea67c) / FRAME_RATE;
                self->effort += rate * (float)self->strokeEffort;
            } else {
                Play(self, MOTION_MISS, MOTION_MISS + 1, 0.0f);
                FUN_000aab70(self);
                SendMiss(self);
                self->step = SERVE_MISSED;
                self->effort += (float)self->strokeEffort;
                FUN_000b4e20(self, 1, 0);
            }
        }
        break;
    }
    case SERVE_MISSED:
        if (FUN_00095a24(self->model, -1))
            self->step = SERVE_START;
        break;
    case SERVE_CATCH: {
        if (FUN_000a14ac(self, &step) >= 0) {
            self->framesLeft = 0;
            self->step = SERVE_START;
            goto again;
        }
        Ball *caught = DAT_003e19f0->ball;
        if (caught->state == 1) {
            float frame = self->model->Frame();
            Vec4 from = caught->Pos();
            Vec4 to = from + self->bounceWay;
            FUN_000c5cc0(caught, &from, &to, 0.0f, 0.0f, 0.0f, &self->random, (float)(11 - (int)frame) / FRAME_RATE);
        }
        if ((int)self->model->Frame() == 11) {
            FUN_000903c8(DAT_003e19f0->ball, 1);
            SendStop(self);
            self->step = SERVE_CAUGHT;
        }
        break;
    }
    case SERVE_CAUGHT:
        if (FUN_000a14ac(self, &step) >= 0) {
            self->framesLeft = 0;
            self->step = SERVE_START;
            goto again;
        }
        if ((int)self->model->Frame() >= 30) {
            self->framesLeft = (int)Raise(self->model->Rest(), DAT_0037aabc);
            self->step = SERVE_START;
        }
        break;
    case SERVE_THROW:
        if ((int)self->model->Frame() == 4) {
            Vec4 pos = FUN_000a1698(self);
            pos.y += DAT_00378884 * DAT_003e19f0->ball->Radius();
            Vec4 speed = pos;
            speed.y = -DAT_003e19f0->ball->Radius();
            FUN_000ae3b8(self, &pos, &speed, THROW_KIND);
            SendThrow(self, pos, speed, THROW_KIND);
            self->step = SERVE_BALL_BACK;
        }
        break;
    case SERVE_BALL_BACK: {
        Ball *thrown = DAT_003e19f0->ball;
        if (thrown->state == 1) {
            Vec4 from = thrown->Pos();
            Vec4 to = from + self->catchWay;
            FUN_000c5cc0(thrown, &from, &to, 0.0f, 0.0f, 0.0f, &self->random, 4.0f / FRAME_RATE);
            self->step = SERVE_TAKE_BALL;
        }
        break;
    }
    case SERVE_TAKE_BALL:
        if ((int)self->model->Frame() == 11) {
            FUN_000903c8(DAT_003e19f0->ball, 1);
            SendStop(self);
            self->step = SERVE_END;
        }
        break;
    case SERVE_END:
        if (self->model->Frame() >= self->model->Length()) {
            self->framesLeft = (int)Raise(self->model->Rest(), DAT_0037aac0);
            self->step = SERVE_START;
        }
        break;
    }
    FUN_000a3d98(self, &step);
    FUN_000a1634(self);
}
