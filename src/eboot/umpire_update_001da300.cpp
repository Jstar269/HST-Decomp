/* HSTMATCH module=EBOOT.BIN start=0x001da300 end=0x001dad88 symbol=FUN_001da300 lang=c++ rodata=0x002c6fa0 */
/* Reconstruction by an AI agent from the disassembly (motion helpers as in umpire_react_001db7f0.cpp); exact match verified; names and types await human review. */
#include "hst/umpire.h"

extern "C" {
extern const Mat4 DAT_002bc410;         /* identity */
extern Game *DAT_003386b0;
extern Rule *DAT_00338b44;
Rally *FUN_0008882c(Game *);
int FUN_000de208(Rule *, int);
unsigned char FUN_000def58(Rule *);
void FUN_00055044(Obj *, const Mat4 *);
void FUN_00057b58(Obj *, int, int, float);
void FUN_00058ddc(Obj *, int, int);
void FUN_00058e50(Obj *, int, float);
void FUN_00058ec4(Obj *, int, float);
void FUN_00058f38(Obj *, float, int);
void FUN_00058fc0(Obj *, int);
void FUN_00059084(Obj *, int);
void FUN_00059174(Obj *);
void FUN_0005f030(Obj *, int, float);
void FUN_0005f0d8(Obj *);
void FUN_0005f110(Obj *, float);
void FUN_000ce754(void *, Mat4 *, int, float, float, int, float);
void FUN_001dad88(Umpire *);
void FUN_001dadf4(Umpire *);
void FUN_001db7f0(Umpire *);
}

static inline void SetSpeed(Obj *o) { FUN_00058ec4(o, -1, 1.0f); o->speed = 1.0f; }
static inline void SetLoop(Obj *o, int loop) { FUN_00058ddc(o, loop, -1); o->loop = loop; }
static inline void Stop(Obj *o) { FUN_00058fc0(o, -1); FUN_0005f110(o, 0.0f); o->rate = 0.0f; }
static inline void Start(Obj *o) { FUN_00059084(o, -1); o->rate = o->speed; }
static inline void SetRate(Obj *o) { o->rate = o->speed; }
static inline void Rewind(Obj *o, float time) { FUN_00058f38(o, time, -1); FUN_0005f110(o, time); }
static inline void ResetTime(Obj *o) { FUN_0005f110(o, 0.0f); o->rate = 0.0f; }
static inline void Step(Obj *o) { FUN_00059174(o); FUN_0005f0d8(o); }

/* One frame of the umpire. */
extern "C" void FUN_001da300(Umpire *self)
{
    switch (self->state) {
    case UMPIRE_START:
        if (self->changed) {
            FUN_00055044(self->model, &self->mat);
            FUN_00057b58(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 0);
            Rewind(self->model, 0.0f);
        }
        self->changed = 0;
        SetState(self, UMPIRE_READY);
        break;
    case UMPIRE_READY:
        if (self->changed) {
            FUN_00057b58(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005f030(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            Stop(self->model);
        }
        self->changed = 0;
        SetState(self, UMPIRE_WATCH);
        break;
    case UMPIRE_IDLE:
        if (self->changed) {
            FUN_00057b58(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005f030(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            Stop(self->model);
        }
        self->changed = 0;
        break;
    case UMPIRE_WATCH:
        if (self->changed) {
            FUN_00057b58(self->model, 0, 4, 0.0f);
            SetSpeed(self->model);
            FUN_0005f030(self->model, 1, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
        }
        Stop(self->model);
        FUN_001dadf4(self);
        self->changed = 0;
        break;
    case UMPIRE_RALLY: {
        self->frame++;
        self->changed = 0;
        Contact contact = DAT_003386b0->ball->contact;
        if (contact.object == self->object) {
            self->frame = 0;
            Rewind(self->model, 0.0f);
            SetState(self, UMPIRE_HIT);
        } else if (self->model->IsDone()) {
            int turn = FUN_0008882c(DAT_003386b0)->turn;
            if (FUN_000de208(DAT_00338b44, turn) || (FUN_000def58(DAT_00338b44) && DAT_00338b44->winner == turn)) {
                Stop(self->model);
                SetState(self, UMPIRE_CALL);
                self->frame = 0;
            } else if (self->model->track[0].motion == 1) {
                FUN_00057b58(self->model, 0, 5, 0.0f);
                SetSpeed(self->model);
                SetLoop(self->model, 1);
                Start(self->model);
                ResetTime(self->model);
            } else if (self->model->track[0].motion == 2) {
                FUN_00057b58(self->model, 0, 6, 0.0f);
                SetSpeed(self->model);
                SetLoop(self->model, 1);
                Start(self->model);
                ResetTime(self->model);
            }
        } else if (self->model->AnyActive() && (unsigned)(self->model->track[0].motion - 5) < 2) {
            if (self->hold) {
                FUN_0005f030(self->model, 2, 0.0f);
                self->model->speed = 1.0f;
                SetLoop(self->model, 1);
                SetRate(self->model);
                self->hold = 0;
            }
            Step(self->model);
        } else {
            FUN_001db7f0(self);
        }
        break;
    }
    case UMPIRE_CALL:
        if (self->changed) {
            FUN_00057b58(self->model, 0, 0, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 1);
            FUN_00058e50(self->model, -1, 8.0f);
            Start(self->model);
        }
        Step(self->model);
        FUN_001dad88(self);
        self->changed = 0;
        break;
    case UMPIRE_HIT:
        if (self->frame == 0) {
            FUN_00057b58(self->model, 0, 3, 0.0f);
            SetSpeed(self->model);
            Start(self->model);
            FUN_0005f030(self->model, 0, 0.0f);
            self->model->speed = 1.0f;
            SetLoop(self->model, 0);
            SetRate(self->model);
            Vec4 pos = DAT_003386b0->ball->pos;
            Mat4 at = DAT_002bc410;
            at.r3 = pos;
            FUN_000ce754(DAT_003386b0->effects->owner, &at, 0, 3500.0f, 1.0f, 1, 0.0f);
        }
        self->changed = 0;
        if (!self->model->IsDone()) {
            self->frame++;
            Step(self->model);
        }
        break;
    case UMPIRE_END:
        if (self->changed) {
            FUN_00057b58(self->model, 0, 0, 0.0f);
            SetSpeed(self->model);
            SetLoop(self->model, 1);
            FUN_00058e50(self->model, -1, 8.0f);
            Start(self->model);
        }
        Step(self->model);
        FUN_001dad88(self);
        self->changed = 0;
        break;
    }
}
