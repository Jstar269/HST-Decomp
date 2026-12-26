/* HSTMATCH module=hstp_trans_main.prx start=0x000d61f8 end=0x000d6b6c symbol=FUN_000d61f8 lang=c++ */
/* Reconstruction by an AI agent: port of shot_fx_step_000d25c8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One step of the shot effects: moves the trail with the ball, leaves a ring behind a ball that comes at the net fast,
   fades and removes the old rings, ends everything at the next hit and advances the extra effect. */
#include "hst/shot_fx.h"
#pragma inline_depth(8)

#define MODE_RALLY 7
#define BALL_HELD 3
#define BALL_HIT 1
#define BALL_STATE_SHOT 4
#define SLOW_BALL_SQ 400.0f         /* 20 squared */
#define LAMP_OFF_FALL (-5.0f)
#define RING_LAST_FRAME 7
#define KMH_PER_MS 3600.0f

extern "C" {
extern const char DAT_0037c690[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0037c6c8[];       /* "Effect" */
extern const char DAT_0037d140[];       /* "false" */
void FUN_000cb244(const char *, ...);
extern const MarkMat4 DAT_002cc260;     /* identity */
extern MarkGame *DAT_003e19f0;
float FUN_00022500(const MarkVec4 *, const MarkVec4 *);
void FUN_000224c0(FxRow *, FxRow *, float);
void *FUN_00000bcc(unsigned);
void FUN_0001ef34(ShotFx *, FxRing *);
void FUN_00055b64(MarkEffect *, const MarkMat4 *);
void FUN_00059ca4(MarkEffect *, int);
void FUN_00059e58(MarkEffect *);
void FUN_0005fec8(MarkEffect *);
void FUN_0005ff00(MarkEffect *, float);
FxRing **FUN_000d8f80(FxList<FxRing *> *, FxRing **, FxTag);
void FUN_000d912c(FxList<FxRing *> *, FxRing *const *, FxTag);
void FUN_000ea2c0(ShotFx *);
void FUN_000ec194(FxGlow *, int);
void FUN_000ecdb0(FxTrail *, const MarkVec4 &, const MarkVec4 &);
FxRing *FUN_000ecec4(void *, FxContext *, const MarkVec4 &, const MarkVec4 &);
}

inline float LengthSq(const MarkVec4 &a) { return FUN_00022500(&a, &a); }

/* The matrix copy is a chain of nested inline helpers, deepest first (stack order of the row temporaries). */
inline void CopyRow0(FxRing *d, FxMat4 *m) { d->place.r0 = m->r0; }
inline void CopyRow1(FxRing *d, FxMat4 *m) { CopyRow0(d, m); d->place.r1 = m->r1; }
inline void CopyRow2(FxRing *d, FxMat4 *m) { CopyRow1(d, m); d->place.r2 = m->r2; }
inline void CopyRow3(FxRing *d, FxMat4 *m) { CopyRow2(d, m); d->place.r3 = m->r3; }

inline void AddRing(ShotFx *self, FxRing *ring, FxMat4 *m)
{
    CopyRow3(ring, m);
    FUN_0001ef34(self, ring);
}

template <class T> inline void PushBack(FxList<T> &list, const T &value)
{
    if (list.count() < list.room()) {
        if (list.size < list.capacity) {
            ++list.size;
            list[list.size - 1] = value;
        } else {
            FUN_000d912c(&list, &value, FxTag());
        }
    } else {
        FUN_000cb244(DAT_0037c690, DAT_0037d140, DAT_0037c6c8, 3476);
        for (;;) {
        }
    }
}

template <class T> inline void RemoveAll(FxList<T> &list)
{
    for (int i = 0; i < list.count(); i++) {
        if (list[i]) {
            delete list[i];
            list[i] = 0;
        }
    }
    list.clear();
}

extern "C" void FUN_000d61f8(ShotFx *self)
{
    MarkBall *ball = DAT_003e19f0->ball;
    if (ball->kind != BALL_HELD) {
        if (self->lamp) {
            MarkVec4 v = ball->GetSpeed();
            float sq = LengthSq(v);
            float y = v.y;
            if (sq < SLOW_BALL_SQ && y >= LAMP_OFF_FALL)
                self->lamp->on = 0;
        }
        self->Follow(DAT_003e19f0->effects->GetPos(), ball->GetSpeed());
    }
    if (self->glow->active) {
        if (DAT_003e19f0->mode == MODE_RALLY)
            self->glow->rally = 1;
        if (ball->kind == BALL_HIT)
            FUN_000ec194(self->glow, 0);
    }
    float speed = LengthSq(ball->GetSpeed());
    float side = self->startZ * DAT_003e19f0->ball->body.place.r3.z;
    if (side < 0.0f)
        self->framesOver++;
    if ((self->kind == 5 || self->kind == 6 || self->kind == 0 || self->kind == 9 || self->kind == 4) && !self->trail &&
        (side >= 0.0f || self->framesOver <= 3) && self->frames <= RING_LAST_FRAME &&
        DAT_003e19f0->ball->bounces == 0 && DAT_003e19f0->ball->state == BALL_STATE_SHOT) {
        MarkBody *body = &DAT_003e19f0->ball->body;
        void *mem = FUN_00000bcc(sizeof(FxRing));
        if (mem)
            mem = FUN_000ecec4(mem, self->context, body->place.r3, DAT_003e19f0->ball->GetSpeed());
        FxRing *ring = (FxRing *)mem;
        FxMat4 m = *(const FxMat4 *)&DAT_002cc260;
        FUN_000224c0(&m.r0, &m.r0, body->size);
        FUN_000224c0(&m.r1, &m.r1, body->size);
        FUN_000224c0(&m.r2, &m.r2, body->size);
        AddRing(self, ring, &m);
        PushBack(self->rings, ring);
    }
    for (FxIter<FxRing *> it = self->rings.begin(); it != self->rings.end(); ++it) {
        float t = KMH_PER_MS * (KMH_PER_MS * speed) / 1000000.0f - 70.0f;
        if (t < 0.0f)
            t = 0.0f;
        if (t > 20.0f)
            t = 20.0f;
        (*it)->alpha = 0.1f + 0.9f * t / 20.0f;
        if ((*it)->life < 0.0f) {
            if (*it) {
                delete *it;
                *it = 0;
            }
            it = FUN_000d8f80(&self->rings, it.at, FxTag()) - 1;
        }
    }
    if (ball->kind == BALL_HIT) {
        self->hitCount = 0;
        self->hitOn = 0;
        RemoveAll(self->hits);
        self->hitOn = 0;
    }
    if (self->trail && ball->kind == BALL_HIT) {
        if (self->trail) {
            delete self->trail;
            self->trail = 0;
        }
    }
    if (self->trail) {
        MarkBody *body = &DAT_003e19f0->ball->body;
        self->trail->alpha = 1.0f;
        FUN_000ecdb0(self->trail, body->place.r3, DAT_003e19f0->ball->GetSpeed());
    }
    self->frames++;
    if (self->effectOn) {
        if (self->effect->IsAtEnd()) {
            self->effectOn = 0;
            MarkEffect *e = self->effect;
            FUN_00059ca4(e, -1);
            FUN_0005ff00(e, 0.0f);
            e->step = 0.0f;
        }
        MarkMat4 m = DAT_002cc260;
        m.r3 = MarkVec4(0.0f, 0.0f, 1.7f, 1.0f);
        FUN_00055b64(self->effect, &m);
        MarkEffect *e = self->effect;
        FUN_00059e58(e);
        FUN_0005fec8(e);
    }
    FUN_000ea2c0(self);
}
