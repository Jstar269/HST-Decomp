/* HSTMATCH module=EBOOT.BIN start=0x00247a7c end=0x002491e4 symbol=FUN_00247a7c lang=c++ rodata=0x002ca56c */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the last track is read through the getter LastTrack() of hst/court_actor.h, no volatile; exact match verified; names and types await human review. */
/* One frame of a court onlooker (fisherman, ninja, snowman ...): waits, reacts when the ball hits it, is knocked away
   or plays its own act, and disappears at the end. */

#pragma inline_depth(8)

#include "hst/court_actor.h"

enum { GAME_MODE_7 = 7 };

extern "C" {
extern Game *DAT_003386b0;
extern Random *DAT_003402a0;
extern Camera *DAT_003313c4;
extern void *DAT_00340284;
extern void *DAT_00338c20;
extern ActorModel *DAT_0034a748; /* the prop the onlookers share */
extern int DAT_0034a750;        /* whose prop it is now */
extern char DAT_0034179c[];
extern const char DAT_002fb264[], DAT_002fb270[], DAT_002fb284[]; /* court_snow, court_Fisherman2, court_ninja3 */
extern const Mat4 DAT_002bc410;
extern float DAT_002faf14[];
extern float DAT_002faeb8[];

Vec4 *FUN_00022434(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022418(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022498(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022518(Vec4 *, const Vec4 *);
double fabs(double);
void FUN_0004d2cc(Mat4 *, const Mat4 *, float);
void FUN_00057b58(float, ActorModel *, int, int);
void FUN_00058ddc(ActorModel *, int, int);
void FUN_00058ec4(float, ActorModel *, int);
void FUN_00058f38(float, ActorModel *, int);
void FUN_00058fc0(ActorModel *, int);
void FUN_0005f110(ActorModel *, float);
void FUN_0005f030(float, ActorModel *, int);
void FUN_00059084(ActorModel *, int);
int FUN_001b28f0(void *, const char *);
Mat4 FUN_00055240(ActorModel *, int);
void FUN_00055044(ActorModel *, const Mat4 *);
void FUN_00059174(ActorModel *);
void FUN_0005f0d8(ActorModel *);
void FUN_000ce754(int, const Mat4 *, int, float, float, int, float);
void FUN_000fb4ac(void *, int);
void FUN_0013076c(void *, const Vec4 *, int, ActorModel *, int);
void FUN_0024747c(CourtActor *);
void FUN_00249200(CourtActor *);
void FUN_0024973c(CourtActor *);
void FUN_002499c0(CourtActor *);
void FUN_0024a504(CourtActor *);
void FUN_0024aaf4(CourtActor *);
void FUN_00247a7c(CourtActor *);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022418(&r, &a, &b); return r; }
/* out = a - b, through a result of its own. */
inline void Subtract(Vec4 &out, const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); out = r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022434(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_00022498(&r, &a, s); return r; }
inline Vec4 operator*(float s, const Vec4 &a) { return a * s; }

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022518(&r, &v);
    r.w = 0.0f;
    return r;
}

static inline float Abs(float x) { return (float)fabs((double)x); }

static inline int Rand(void)
{
    Random *g = DAT_003402a0;
    unsigned s = g->seed * 0x343fd + 0x269ec3;
    g->seed = s;
    return (s >> 16) & 0x7fff;
}

static inline void SetLoop(ActorModel *model, unsigned char loop)
{
    FUN_00058ddc(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(ActorModel *model, float speed)
{
    FUN_00058ec4(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(ActorModel *model)
{
    FUN_00059084(model, -1);
    model->speedBefore = model->speed;
}

static inline void SetFrame(ActorModel *model, float frame)
{
    FUN_00058f38(frame, model, -1);
    FUN_0005f110(model, frame);
}

static inline void Stop(ActorModel *model)
{
    FUN_00058fc0(model, -1);
    FUN_0005f110(model, 0.0f);
    model->speedBefore = 0.0f;
}

static inline void Step(ActorModel *model)
{
    FUN_00059174(model);
    FUN_0005f0d8(model);
}

/* Moves out of sight, under the court. */
inline void CourtActor::Hide()
{
    pos.y = 10.0f;
    place.r3 = pos;
    FUN_00055044(&idle, &place);
    FUN_00055044(shape, &place);
    visible = 0;
}

void FUN_00247a7c(CourtActor *self)
{
    switch (self->state) {
    case ACTOR_START:
        self->SetState(ACTOR_IDLE);
        FUN_0024747c(self);
        break;
    case ACTOR_IDLE: {
        if (self->changed && (self->kind == 113 || self->kind == 114 || self->kind == 115 || self->kind == 102)) {
            if (self->kind == 102 && self->hits == 0) {
                /* not hit yet: only the idle model moves */
            } else if (self->kind == 102 && self->hits == 1) {
                FUN_00057b58(0.0f, &self->act, 0, 1);
                SetSpeed(&self->act, 1.0f);
                SetLoop(&self->act, 0);
                if (self->late)
                    SetFrame(&self->act, 30.0f);
                else
                    SetFrame(&self->act, 0.0f);
                KeepSpeed(&self->act);
            } else if (self->hits == 0) {
                FUN_00057b58(0.0f, &self->idle, 0, 0);
                if (self->kind == 113)
                    FUN_0005f030(0.0f, &self->idle, 1);
            } else if (self->hits == 1) {
                FUN_00057b58(0.0f, &self->idle, 0, 1);
                if (self->kind == 113)
                    FUN_0005f030(0.0f, &self->idle, 0);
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
            FUN_00057b58(0.0f, &self->idle, 0, 0);
            SetSpeed(&self->idle, 1.0f);
            SetLoop(&self->idle, 1);
            KeepSpeed(&self->idle);
        }
        if (self->placeProp && self->kind == 100) {
            FUN_00057b58(0.0f, DAT_0034a748, 0, 0);
            SetSpeed(DAT_0034a748, 1.0f);
            DAT_0034a748->speed = 1.0f;
            FUN_0005f030(0.0f, DAT_0034a748, 0);
            SetLoop(DAT_0034a748, 1);
            KeepSpeed(DAT_0034a748);
            Mat4 m;
            Vec4 pos = self->pos;
            if (pos.z > 0.0f) {
                pos.z += 0.5f;
                m = DAT_002bc410;
                FUN_0004d2cc(&m, &m, 3.14159274f);
                m.r3 = pos;
            } else {
                pos.z -= 0.5f;
                m = DAT_002bc410;
                m.r3 = pos;
            }
            if (!self->held) {
                FUN_00055044(DAT_0034a748, &m);
                DAT_0034a750 = self->id;
                self->propOn = 1;
            }
            self->placeProp = 0;
        }
        self->changed = 0;
        if (self->propOn && self->kind == 100 && DAT_0034a750 == self->id)
            Step(DAT_0034a748);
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
        Hit hit = DAT_003386b0->court->hit;
        if (hit.model == self->shape) {
            switch (self->kind) {
            default:
                if (self->kind == 113 || self->kind == 114 || self->kind == 115 || self->kind == 102) {
                    if (self->hits == 0) {
                        self->hits = 1;
                        self->time = DAT_003386b0->match->serve;
                        self->SetState(ACTOR_ACT);
                        self->SetState(ACTOR_IDLE);
                        if (self->kind == 102)
                            FUN_001b28f0(DAT_0034179c, DAT_002fb264);
                        else if (self->kind == 114)
                            FUN_001b28f0(DAT_0034179c, DAT_002fb270);
                        else if (self->kind == 115)
                            FUN_001b28f0(DAT_0034179c, DAT_002fb284);
                        FUN_0013076c(DAT_00340284, &self->pos, self->kind, &self->act, 0);
                        self->points = 1;
                        break;
                    }
                }
                self->frame = 0;
                self->hits = 2;
                self->SetState(ACTOR_ACT);
                self->time = DAT_003386b0->match->serve;
                if (self->kind == 113 || self->kind == 114 || self->kind == 102)
                    self->points = 2;
                else
                    self->points = 1;
                break;
            case 151:
            case 150: {
                self->SetState(ACTOR_KNOCKED);
                self->time = DAT_003386b0->match->serve;
                self->vel = DAT_002faf14[self->index] * DAT_003386b0->court->BallVel();
                float limit = Abs(DAT_002faeb8[self->index]);
                float speed = Abs(self->vel.y);
                if (limit > speed)
                    self->vel.y = DAT_002faeb8[self->index];
                else
                    self->vel.y = -self->vel.y;
                break;
            }
            }
            Mat4 place = DAT_002bc410;
            Vec4 dir;
            Subtract(dir, DAT_003313c4->eye, DAT_003386b0->court->ballPos);
            dir = Normalize(dir);
            place.r3 = DAT_003386b0->court->ballPos + 0.3f * dir;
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
            FUN_000ce754(DAT_003386b0->effects->particles, &place, effect, 3500.0f, 1.0f, 1, 0.0f);
            FUN_000fb4ac(DAT_00338c20, 0);
        }
        break;
    }
    case ACTOR_KNOCKED:
        if (self->changed) {
            Mat4 m = DAT_002bc410;
            m.r3.y = 10.0f;
            FUN_00055044(self->shape, &m);
        }
        FUN_0024a504(self);
        self->changed = 0;
        FUN_0024aaf4(self);
        break;
    case ACTOR_ACT:
        if (self->changed) {
            FUN_00057b58(0.0f, &self->act, 0, 0);
            SetSpeed(&self->act, 1.0f);
            if (self->kind == 119)
                SetLoop(&self->act, 1);
            else
                SetLoop(&self->act, 0);
            if (self->kind == 114)
                FUN_0005f030(0.0f, &self->act, 0);
            SetFrame(&self->act, 0.0f);
            KeepSpeed(&self->act);
            if (self->kind != 102 && self->kind != 110 && self->kind != 119) {
                Mat4 m = DAT_002bc410;
                m.r3.y = 10.0f;
                FUN_00055044(self->shape, &m);
            }
            if (self->kind == 109) {
                if (self->always || (DAT_003386b0->mode != GAME_MODE_7 && Rand() % 4 == 0)) {
                    self->propPos = self->pos;
                    self->propDir = Vec4(0.0f, 0.0f, 0.0f, 1.0f) - self->pos;
                    self->propDir.y = 0.0f;
                    self->propDir = Normalize(self->propDir);
                    self->propDir.y = -0.3f;
                    self->propDir = Normalize(self->propDir);
                    self->propOn = 1;
                    self->always = 1;
                    FUN_00057b58(0.0f, DAT_0034a748, 0, 0);
                    SetSpeed(DAT_0034a748, 1.0f);
                    SetLoop(DAT_0034a748, 1);
                    KeepSpeed(DAT_0034a748);
                    self->propTime = 0;
                }
            } else if (self->kind == 111) {
                /* FUN_0024973c starts the prop itself */
            } else if (DAT_0034a750 == self->id && self->kind == 100) {
                FUN_00057b58(0.0f, DAT_0034a748, 0, 1);
                SetSpeed(DAT_0034a748, 1.0f);
                DAT_0034a748->speed = 1.0f;
                FUN_0005f030(0.0f, DAT_0034a748, 1);
                SetLoop(DAT_0034a748, 0);
                KeepSpeed(DAT_0034a748);
            }
            if (self->visible)
                FUN_0013076c(DAT_00340284, &self->pos, self->kind, &self->act, 0);
        }
        FUN_0024a504(self);
        FUN_002499c0(self);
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
                Mat4 m = DAT_002bc410;
                m.r3 = FUN_00055240(&self->act, self->joint[0]).r3;
                FUN_000ce754(DAT_003386b0->effects->particles, &m, 538, 3500.0f, 1.0f, 1, 0.0f);
            }
            self->frame++;
        }
        if (self->propOn && self->kind == 109)
            FUN_00249200(self);
        else if (self->propOn && self->kind == 111)
            FUN_0024973c(self);
        else if (self->propOn && self->kind == 100 && DAT_0034a750 == self->id)
            Step(DAT_0034a748);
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
            FUN_00249200(self);
            if (self->propTime == 90)
                self->propOn = 0;
        } else if (self->propOn && self->kind == 111) {
            FUN_0024973c(self);
            if (self->propTime >= 200)
                self->propOn = 0;
        }
        self->changed = 0;
        break;
    }
}
