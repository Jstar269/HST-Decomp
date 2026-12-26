/* HSTMATCH module=hstp_trans_main.prx start=0x001e83e4 end=0x001e8e6c symbol=FUN_001e83e4 lang=c++ rodata=0x002d73e0 */
/* Reconstruction by an AI agent: port of umpire_update_001da300.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define UMPIRE_POINT C_0004c898
#include "hst/umpire.h"

extern "C" {
extern const Mat4 DAT_002cc260;         /* identity */
extern Game *DAT_003e19f0;
extern Rule *DAT_003e1e84;
Rally *FUN_00089f84(Game *);
int FUN_000e23f4(Rule *, int);
unsigned char FUN_000e3144(Rule *);
void FUN_00055b64(Obj *, const Mat4 *);
void FUN_000587ac(Obj *, int, int, float);
void FUN_00059ac0(Obj *, int, int);
void FUN_00059b34(Obj *, int, float);
void FUN_00059ba8(Obj *, int, float);
void FUN_00059c1c(Obj *, float, int);
void FUN_00059ca4(Obj *, int);
void FUN_00059d68(Obj *, int);
void FUN_00059e58(Obj *);
void FUN_0005fe20(Obj *, int, float);
void FUN_0005fec8(Obj *);
void FUN_0005ff00(Obj *, float);
void FUN_000d2350(void *, Mat4 *, int, float, float, int, float);
void FUN_001e8e6c(Umpire *);
void FUN_001e8ed8(Umpire *);
void FUN_001e9990(Umpire *);
}

static inline void SetSpeed(Obj *o) { FUN_00059ba8(o, -1, 1.0f); o->speed = 1.0f; }
static inline void SetLoop(Obj *o, int loop) { FUN_00059ac0(o, loop, -1); o->loop = loop; }
static inline void Stop(Obj *o) { FUN_00059ca4(o, -1); FUN_0005ff00(o, 0.0f); o->rate = 0.0f; }
static inline void Start(Obj *o) { FUN_00059d68(o, -1); o->rate = o->speed; }
static inline void SetRate(Obj *o) { o->rate = o->speed; }
static inline void Rewind(Obj *o, float time) { FUN_00059c1c(o, time, -1); FUN_0005ff00(o, time); }
static inline void ResetTime(Obj *o) { FUN_0005ff00(o, 0.0f); o->rate = 0.0f; }
static inline void Step(Obj *o) { FUN_00059e58(o); FUN_0005fec8(o); }

/* One frame of the umpire. */
extern "C" void FUN_001e83e4(Umpire *self)
{
    switch (self->state) {
    case UMPIRE_START:
        if (self->changed) {
            FUN_00055b64(self->model, &self->mat);
            FUN_000587ac(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 0);
            Rewind(self->model, 0.0f);
        }
        self->changed = 0;
        SetState(self, UMPIRE_READY);
        break;
    case UMPIRE_READY:
        if (self->changed) {
            FUN_000587ac(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005fe20(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            Stop(self->model);
        }
        self->changed = 0;
        SetState(self, UMPIRE_WATCH);
        break;
    case UMPIRE_IDLE:
        if (self->changed) {
            FUN_000587ac(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005fe20(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            Stop(self->model);
        }
        self->changed = 0;
        break;
    case UMPIRE_WATCH:
        if (self->changed) {
            FUN_000587ac(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005fe20(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
        }
        Stop(self->model);
        FUN_001e8ed8(self);
        self->changed = 0;
        break;
    case UMPIRE_RALLY: {
        self->frame++;
        self->changed = 0;
        Contact contact = DAT_003e19f0->ball->contact;
        if (contact.object == self->object) {
            self->frame = 0;
            Rewind(self->model, 0.0f);
            SetState(self, UMPIRE_HIT);
        } else if (self->model->IsDone()) {
            int turn = FUN_00089f84(DAT_003e19f0)->turn;
            if (FUN_000e23f4(DAT_003e1e84, turn) || (FUN_000e3144(DAT_003e1e84) && DAT_003e1e84->winner == turn)) {
                Stop(self->model);
                SetState(self, UMPIRE_CALL);
                self->frame = 0;
            } else if (self->model->track[0].motion == 1) {
                FUN_000587ac(self->model, 0, 5, 0.0f);
                SetSpeed(self->model);
                SetLoop(self->model, 1);
                Start(self->model);
                ResetTime(self->model);
            } else if (self->model->track[0].motion == 2) {
                FUN_000587ac(self->model, 0, 6, 0.0f);
                SetSpeed(self->model);
                SetLoop(self->model, 1);
                Start(self->model);
                ResetTime(self->model);
            }
        } else if (self->model->AnyActive() && (unsigned)(self->model->track[0].motion - 5) < 2) {
            if (self->hold) {
                FUN_0005fe20(self->model, 2, 0.0f);
                self->model->speed = 1.0f;
                SetLoop(self->model, 1);
                SetRate(self->model);
                self->hold = 0;
            }
            Step(self->model);
        } else {
            FUN_001e9990(self);
        }
        break;
    }
    case UMPIRE_CALL:
        if (self->changed) {
            FUN_000587ac(self->model, 0, 0, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 1);
            FUN_00059b34(self->model, -1, 8.0f);
            Start(self->model);
        }
        Step(self->model);
        FUN_001e8e6c(self);
        self->changed = 0;
        break;
    case UMPIRE_HIT:
        if (self->frame == 0) {
            FUN_000587ac(self->model, 0, 3, 0.0f);
            SetSpeed(self->model);
            Start(self->model);
            FUN_0005fe20(self->model, 0, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            SetRate(self->model);
            Vec4 pos = DAT_003e19f0->ball->pos;
            Mat4 at = DAT_002cc260;
            at.r3 = pos;
            FUN_000d2350(DAT_003e19f0->effects->owner, &at, 0, 3500.0f, 1.0f, 1, 0.0f);
        }
        self->changed = 0;
        if (!self->model->IsDone()) {
            self->frame++;
            Step(self->model);
        }
        break;
    case UMPIRE_END:
        if (self->changed) {
            FUN_000587ac(self->model, 0, 0, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 1);
            FUN_00059b34(self->model, -1, 8.0f);
            Start(self->model);
        }
        Step(self->model);
        FUN_001e8e6c(self);
        self->changed = 0;
        break;
    }
}
