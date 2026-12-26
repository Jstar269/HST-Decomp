/* HSTMATCH module=hstp_trans_main.prx start=0x00257c84 end=0x002593ec symbol=FUN_00257c84 lang=c++ rodata=0x002dab2c */
/* Reconstruction by an AI agent: port of court_actor_update_00247a7c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: volatile on the last track number (lastTrack in the shared header), so that it is read again. */
/* One frame of a court onlooker (fisherman, ninja, snowman ...): waits, reacts when the ball hits it, is knocked away
   or plays its own act, and disappears at the end. */

#pragma inline_depth(8)

#include "hst/court_actor.h"

enum { GAME_MODE_7 = 7 };

extern "C" {
extern Game *DAT_003e19f0;
extern Random *DAT_003e95e0;
extern Camera *DAT_003da704;
extern void *DAT_003e95c4;
extern void *DAT_003e1f60;
extern ActorModel *DAT_003f3a78; /* the prop the onlookers share */
extern int DAT_003f3a80;        /* whose prop it is now */
extern char DAT_003eaad8[];
extern const char DAT_003a3c3c[], DAT_003a3c48[], DAT_003a3c5c[]; /* court_snow, court_Fisherman2, court_ninja3 */
extern const Mat4 DAT_002cc260;
extern float DAT_003a38ec[];
extern float DAT_003a3890[];

Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
double fabs(double);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_000587ac(float, ActorModel *, int, int);
void FUN_00059ac0(ActorModel *, int, int);
void FUN_00059ba8(float, ActorModel *, int);
void FUN_00059c1c(float, ActorModel *, int);
void FUN_00059ca4(ActorModel *, int);
void FUN_0005ff00(ActorModel *, float);
void FUN_0005fe20(float, ActorModel *, int);
void FUN_00059d68(ActorModel *, int);
int FUN_001c0984(void *, const char *);
Mat4 FUN_00055d60(ActorModel *, int);
void FUN_00055b64(ActorModel *, const Mat4 *);
void FUN_00059e58(ActorModel *);
void FUN_0005fec8(ActorModel *);
void FUN_000d2350(int, const Mat4 *, int, float, float, int, float);
void FUN_00100be8(void *, int);
void FUN_0013bd24(void *, const Vec4 *, int, ActorModel *, int);
void FUN_00257684(CourtActor *);
void FUN_00259408(CourtActor *);
void FUN_00259944(CourtActor *);
void FUN_00259bc8(CourtActor *);
void FUN_0025a70c(CourtActor *);
void FUN_0025acfc(CourtActor *);
void FUN_00257c84(CourtActor *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
/* out = a - b, through a result of its own. */
inline void Subtract(Vec4 &out, const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); out = r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator*(float s, const Vec4 &a) { return a * s; }

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

static inline float Abs(float x) { return (float)fabs((double)x); }

static inline int Rand(void)
{
    Random *g = DAT_003e95e0;
    unsigned s = g->seed * 0x343fd + 0x269ec3;
    g->seed = s;
    return (s >> 16) & 0x7fff;
}

static inline void SetLoop(ActorModel *model, unsigned char loop)
{
    FUN_00059ac0(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(ActorModel *model, float speed)
{
    FUN_00059ba8(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(ActorModel *model)
{
    FUN_00059d68(model, -1);
    model->speedBefore = model->speed;
}

static inline void SetFrame(ActorModel *model, float frame)
{
    FUN_00059c1c(frame, model, -1);
    FUN_0005ff00(model, frame);
}

static inline void Stop(ActorModel *model)
{
    FUN_00059ca4(model, -1);
    FUN_0005ff00(model, 0.0f);
    model->speedBefore = 0.0f;
}

static inline void Step(ActorModel *model)
{
    FUN_00059e58(model);
    FUN_0005fec8(model);
}

/* Moves out of sight, under the court. */
inline void CourtActor::Hide()
{
    pos.y = 10.0f;
    place.r3 = pos;
    FUN_00055b64(&idle, &place);
    FUN_00055b64(shape, &place);
    visible = 0;
}

void FUN_00257c84(CourtActor *self)
{
    switch (self->state) {
    case ACTOR_START:
        self->SetState(ACTOR_IDLE);
        FUN_00257684(self);
        break;
    case ACTOR_IDLE: {
        if (self->changed && (self->kind == 113 || self->kind == 114 || self->kind == 115 || self->kind == 102)) {
            if (self->kind == 102 && self->hits == 0) {
                /* not hit yet: only the idle model moves */
            } else if (self->kind == 102 && self->hits == 1) {
                FUN_000587ac(0.0f, &self->act, 0, 1);
                SetSpeed(&self->act, 1.0f);
                SetLoop(&self->act, 0);
                if (self->late)
                    SetFrame(&self->act, 30.0f);
                else
                    SetFrame(&self->act, 0.0f);
                KeepSpeed(&self->act);
            } else if (self->hits == 0) {
                FUN_000587ac(0.0f, &self->idle, 0, 0);
                if (self->kind == 113)
                    FUN_0005fe20(0.0f, &self->idle, 1);
            } else if (self->hits == 1) {
                FUN_000587ac(0.0f, &self->idle, 0, 1);
                if (self->kind == 113)
                    FUN_0005fe20(0.0f, &self->idle, 0);
            }
            SetSpeed(&self->idle, 1.0f);
            if (self->kind == 115 && self->hits == 1)
                SetLoop(&self->idle, 0);
            else
                SetLoop(&self->idle, 1);
            if (self->kind == 113)
                self->idle.speed = 1.0f;
            KeepSpeed(&self->idle);
        } else if (self->changed && self->kind == 116) {
            FUN_000587ac(0.0f, &self->idle, 0, 0);
            SetSpeed(&self->idle, 1.0f);
            SetLoop(&self->idle, 1);
            KeepSpeed(&self->idle);
        }
        if (self->placeProp && self->kind == 100) {
            FUN_000587ac(0.0f, DAT_003f3a78, 0, 0);
            SetSpeed(DAT_003f3a78, 1.0f);
            DAT_003f3a78->speed = 1.0f;
            FUN_0005fe20(0.0f, DAT_003f3a78, 0);
            SetLoop(DAT_003f3a78, 1);
            KeepSpeed(DAT_003f3a78);
            Mat4 m;
            Vec4 pos = self->pos;
            if (pos.z > 0.0f) {
                pos.z += 0.5f;
                m = DAT_002cc260;
                FUN_0004d644(&m, &m, 3.14159274f);
                m.r3 = pos;
            } else {
                pos.z -= 0.5f;
                m = DAT_002cc260;
                m.r3 = pos;
            }
            if (!self->held) {
                FUN_00055b64(DAT_003f3a78, &m);
                DAT_003f3a80 = self->id;
                self->propOn = 1;
            }
            self->placeProp = 0;
        }
        self->changed = 0;
        if (self->propOn && self->kind == 100 && DAT_003f3a80 == self->id)
            Step(DAT_003f3a78);
        if (self->kind == 113 || self->kind == 114 || self->kind == 115 || self->kind == 116) {
            if (self->idle.IsDone() && self->hits == 1) {
                self->done = 1;
                if (self->kind == 115) {
                    self->SetState(ACTOR_ACT);
                    self->hits = 2;
                } else {
                    SetFrame(&self->idle, 0.0f);
                    Stop(&self->idle);
                    Step(&self->idle);
                }
            } else if (!self->done) {
                Step(&self->idle);
            }
        }
        if (self->kind == 102 && self->hits == 1)
            Step(&self->act);
        Hit hit = DAT_003e19f0->court->hit;
        if (hit.model == self->shape) {
            switch (self->kind) {
            default:
                if (self->kind == 113 || self->kind == 114 || self->kind == 115 || self->kind == 102) {
                    if (self->hits == 0) {
                        self->hits = 1;
                        self->time = DAT_003e19f0->match->serve;
                        self->SetState(ACTOR_ACT);
                        self->SetState(ACTOR_IDLE);
                        if (self->kind == 102)
                            FUN_001c0984(DAT_003eaad8, DAT_003a3c3c);
                        else if (self->kind == 114)
                            FUN_001c0984(DAT_003eaad8, DAT_003a3c48);
                        else if (self->kind == 115)
                            FUN_001c0984(DAT_003eaad8, DAT_003a3c5c);
                        FUN_0013bd24(DAT_003e95c4, &self->pos, self->kind, &self->act, 0);
                        self->points = 1;
                        break;
                    }
                }
                self->frame = 0;
                self->hits = 2;
                self->SetState(ACTOR_ACT);
                self->time = DAT_003e19f0->match->serve;
                if (self->kind == 113 || self->kind == 114 || self->kind == 102)
                    self->points = 2;
                else
                    self->points = 1;
                break;
            case 151:
            case 150: {
                self->SetState(ACTOR_KNOCKED);
                self->time = DAT_003e19f0->match->serve;
                self->vel = DAT_003a38ec[self->index] * DAT_003e19f0->court->BallVel();
                float limit = Abs(DAT_003a3890[self->index]);
                float speed = Abs(self->vel.y);
                if (limit > speed)
                    self->vel.y = DAT_003a3890[self->index];
                else
                    self->vel.y = -self->vel.y;
                break;
            }
            }
            Mat4 place = DAT_002cc260;
            Vec4 dir;
            Subtract(dir, DAT_003da704->eye, DAT_003e19f0->court->ballPos);
            dir = Normalize(dir);
            place.r3 = DAT_003e19f0->court->ballPos + 0.3f * dir;
            int effect;
            if (self->kind == 113)
                effect = 540;
            else if (self->kind == 102)
                effect = 552;
            else if (self->kind == 112 || self->kind == 106)
                effect = 554;
            else if (self->kind == 110)
                effect = 555;
            else
                effect = 515;
            FUN_000d2350(DAT_003e19f0->effects->particles, &place, effect, 3500.0f, 1.0f, 1, 0.0f);
            FUN_00100be8(DAT_003e1f60, 0);
        }
        break;
    }
    case ACTOR_KNOCKED:
        if (self->changed) {
            Mat4 m = DAT_002cc260;
            m.r3.y = 10.0f;
            FUN_00055b64(self->shape, &m);
        }
        FUN_0025a70c(self);
        self->changed = 0;
        FUN_0025acfc(self);
        break;
    case ACTOR_ACT:
        if (self->changed) {
            FUN_000587ac(0.0f, &self->act, 0, 0);
            SetSpeed(&self->act, 1.0f);
            if (self->kind == 119)
                SetLoop(&self->act, 1);
            else
                SetLoop(&self->act, 0);
            if (self->kind == 114)
                FUN_0005fe20(0.0f, &self->act, 0);
            SetFrame(&self->act, 0.0f);
            KeepSpeed(&self->act);
            if (self->kind != 102 && self->kind != 110 && self->kind != 119) {
                Mat4 m = DAT_002cc260;
                m.r3.y = 10.0f;
                FUN_00055b64(self->shape, &m);
            }
            if (self->kind == 109) {
                if (self->always || (DAT_003e19f0->mode != GAME_MODE_7 && Rand() % 4 == 0)) {
                    self->propPos = self->pos;
                    self->propDir = Vec4(0.0f, 0.0f, 0.0f, 1.0f) - self->pos;
                    self->propDir.y = 0.0f;
                    self->propDir = Normalize(self->propDir);
                    self->propDir.y = -0.3f;
                    self->propDir = Normalize(self->propDir);
                    self->propOn = 1;
                    self->always = 1;
                    FUN_000587ac(0.0f, DAT_003f3a78, 0, 0);
                    SetSpeed(DAT_003f3a78, 1.0f);
                    SetLoop(DAT_003f3a78, 1);
                    KeepSpeed(DAT_003f3a78);
                    self->propTime = 0;
                }
            } else if (self->kind == 111) {
                /* FUN_00259944 starts the prop itself */
            } else if (DAT_003f3a80 == self->id && self->kind == 100) {
                FUN_000587ac(0.0f, DAT_003f3a78, 0, 1);
                SetSpeed(DAT_003f3a78, 1.0f);
                DAT_003f3a78->speed = 1.0f;
                FUN_0005fe20(0.0f, DAT_003f3a78, 1);
                SetLoop(DAT_003f3a78, 0);
                KeepSpeed(DAT_003f3a78);
            }
            if (self->visible)
                FUN_0013bd24(DAT_003e95c4, &self->pos, self->kind, &self->act, 0);
        }
        FUN_0025a70c(self);
        FUN_00259bc8(self);
        self->changed = 0;
        if (self->act.IsDone()) {
            self->frame++;
            if (self->kind != 102 && self->kind != 110) {
                if (self->frame > 120 || self->kind == 115)
                    self->SetState(ACTOR_LEAVE);
            } else if (self->kind == 110) {
                Stop(&self->act);
                self->SetState(ACTOR_IDLE);
            }
        }
        if (self->kind == 117)
            self->act.shownFrame = (float)(int)self->act.track[0].frame;
        Step(&self->act);
        if (self->kind == 119) {
            if (self->frame % 15 == 0) {
                Mat4 m = DAT_002cc260;
                m.r3 = FUN_00055d60(&self->act, self->joint[0]).r3;
                FUN_000d2350(DAT_003e19f0->effects->particles, &m, 538, 3500.0f, 1.0f, 1, 0.0f);
            }
            self->frame++;
        }
        if (self->propOn && self->kind == 109)
            FUN_00259408(self);
        else if (self->propOn && self->kind == 111)
            FUN_00259944(self);
        else if (self->propOn && self->kind == 100 && DAT_003f3a80 == self->id)
            Step(DAT_003f3a78);
        break;
    case ACTOR_GONE:
        if (self->changed)
            self->Hide();
        self->changed = 0;
        break;
    case ACTOR_LEAVE:
        if (self->changed)
            self->Hide();
        if (self->propOn && self->kind == 109) {
            FUN_00259408(self);
            if (self->propTime == 90)
                self->propOn = 0;
        } else if (self->propOn && self->kind == 111) {
            FUN_00259944(self);
            if (self->propTime >= 200)
                self->propOn = 0;
        }
        self->changed = 0;
        break;
    }
}
