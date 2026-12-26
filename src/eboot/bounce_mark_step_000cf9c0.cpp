/* HSTMATCH module=EBOOT.BIN start=0x000cf9c0 end=0x000d0364 symbol=FUN_000cf9c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* One step of the ball's hit mark: places the mark a little in front of the ball (toward the camera), starts the
   effect that belongs to the hit, sends the ground quads and advances the extra effect. */
#define MARK_VEC_ADD FUN_00022418
#define MARK_VEC_SUB FUN_00022434
#define MARK_VEC_SCALE FUN_00022498
#define MARK_VEC_NORMAL FUN_00022518
#include "hst/bounce_mark.h"
#pragma inline_depth(8)

#define SHOW_MARK 0x1000
#define MODE_RALLY 7
#define PLAYER_STATE_OUT 3
#define BALL_STATE_OUT 3
#define FAST_SPEED_SQ 376.36f   /* 19.4 squared */
#define SLOW_SPEED_SQ 225.0f    /* 15 squared */
#define EXTRA_STAGE 3
#define GROUND_Y (-0.01f)
#define SHOW_TIME 300

struct Camera {
    char pad000[0x1d0];
    MarkVec4 eye;           /* 0x1d0 */
};

struct FootTable;

extern "C" {
extern unsigned DAT_002d5ab0;
extern Camera *DAT_003313c4;
extern MarkGame *DAT_003386b0;
extern unsigned char DAT_00338b04;
extern MarkRule *DAT_00338b44;
extern FootTable *DAT_00340284;
extern MarkStage *DAT_003402a0;
float FUN_000224d8(const MarkVec4 *, const MarkVec4 *);
void FUN_0001d998(MarkMat4 *, const MarkVec4 *);
void FUN_00055044(B_00056b98 *, const MarkMat4 *);
void FUN_0005f030(B_00056b98 *, int, float);
unsigned char FUN_00057b58(B_00056b98 *, int, int, float);
void FUN_00058ec4(B_00056b98 *, int, float);
void FUN_00059084(B_00056b98 *, int);
void FUN_00059174(B_00056b98 *);
void FUN_0005f0d8(B_00056b98 *);
void FUN_00058fc0(B_00056b98 *, int);
void FUN_0005f110(B_00056b98 *, float);
void FUN_000cf54c(BounceMark *, int, MarkVec4);
void FUN_000d0580(BounceMark *, int);
int FUN_001181c0(MarkRally *);
int FUN_000de298(MarkRule *, int);
void FUN_0013076c(FootTable *, const MarkVec4 *, int, B_00056b98 *, int);
void FUN_000ecbf0(void *, unsigned, float, const MarkMat4 *, int, int, float);
}


inline float LengthSq(const MarkVec4 &a) { return FUN_000224d8(&a, &a); }

/* Matrix of a mark that lies flat and points along `dir`. */
inline void FlatFrame(MarkMat4 &m, const MarkVec4 &dir)
{
    FUN_0001d998(&m, &dir);
    m.r0.y = 0.0f;
    m.r2.y = 0.0f;
    m.r0 = m.r0.Normal();
    m.r2 = m.r2.Normal();
    m.r1 = MarkVec4(0.0f, 1.0f, 0.0f, 0.0f);
}

inline void Rewind(MarkEffect *e)
{
    e->delay = 0;
    FUN_0005f030(e, 0, 0.0f);
    FUN_00057b58(e, 0, 0, 0.0f);
    e->speed = 1.0f;
    FUN_00058ec4(e, -1, 1.0f);
    e->speed = 1.0f;
    e->step = 1.0f;
    FUN_00059084(e, -1);
}

extern "C" void FUN_000cf9c0(BounceMark *self)
{
    if (!(DAT_002d5ab0 & SHOW_MARK))
        return;
    MarkBall *ball = DAT_003386b0->ball;
    for (int i = 0; i < 4; i++) {
        MarkPlayer *p = DAT_003386b0->player[i];
        if (p && p->active && p->state == PLAYER_STATE_OUT)
            return;
    }
    if (ball->state == BALL_STATE_OUT)
        return;
    if (ball->inPlay) {
        if (!self->served) {
            MarkVec4 at = DAT_003386b0->effects->pos;
            FUN_000cf54c(self, 1, at);
            self->served = 1;
        }
    } else if (ball->kind == 1 && ball->bounces == 1) {
        MarkVec4 pos = (DAT_003313c4->eye - ball->body.place.r3).Normal() * 0.07f + ball->body.place.r3;
        MarkEffects *effects = DAT_003386b0->effects;
        bool special = effects->kind[effects->player].kind == 2;
        self->served = 0;
        FUN_000d0580(self, 2);
        MarkEffect *cur = self->current;
        if (cur) {
            if (!cur->IsPlaying())
                Rewind(cur);
            MarkMat4 m;
            FlatFrame(m, ball->GetSpeed());
            m.r3 = pos;
            FUN_00055044(self->current, &m);
            self->pos = pos;
            if (DAT_003402a0->id == EXTRA_STAGE && special && self->current == self->effect[1]) {
                self->extraOn = 1;
                FUN_00055044(self->extra, &m);
                B_00056b98 *e = self->extra;
                FUN_00058ec4(e, -1, 1.0f);
                e->speed = 1.0f;
                e = self->extra;
                FUN_00059084(e, -1);
                e->step = e->speed;
                DAT_003402a0->extraShown = 1;
                FUN_0013076c(DAT_00340284, &pos, SHOW_TIME, self->extra, 0);
            }
        }
        FUN_000cf54c(self, 0, pos);
        DAT_00338b04 = 0;
        float speed = LengthSq(ball->GetSpeed());
        if ((special || speed >= SLOW_SPEED_SQ) && !ball->inPlay && !FUN_000de298(DAT_00338b44, -1)) {
            if (DAT_003386b0->mode != MODE_RALLY) {
                MarkMat4 m;
                FlatFrame(m, ball->GetSpeed());
                m.r3 = pos;
                m.r3.y = GROUND_Y;
                FUN_000ecbf0(DAT_003386b0->effects->quads, 4, 1.5f, &m, SHOW_TIME, self->color, self->alpha);
            } else if (DAT_003386b0->mode == MODE_RALLY && !DAT_00338b44->unk84 && !FUN_000de298(DAT_00338b44, -1)) {
                if (!(DAT_003386b0->rally->needed > FUN_001181c0(DAT_003386b0->rally) && speed >= FAST_SPEED_SQ)) {
                    MarkMat4 m;
                    FlatFrame(m, ball->GetSpeed());
                    m.r3 = pos;
                    m.r3.y = GROUND_Y;
                    FUN_000ecbf0(DAT_003386b0->effects->quads, 4, 1.5f, &m, SHOW_TIME, self->color, self->alpha);
                }
            }
        } else if (DAT_003386b0->mode == MODE_RALLY) {
            if (DAT_003386b0->rally->needed > FUN_001181c0(DAT_003386b0->rally) && FUN_000de298(DAT_00338b44, -1)) {
                MarkMat4 m;
                FlatFrame(m, ball->GetSpeed());
                m.r3 = pos;
                m.r3.y = GROUND_Y;
                FUN_000ecbf0(DAT_003386b0->effects->quads, 5, 1.5f, &m, SHOW_TIME, 0, 64.0f);
            }
        }
    }
    if (self->current && self->current->IsFinished())
        self->current = 0;
    if (self->extraOn) {
        B_00056b98 *e = self->extra;
        FUN_00059174(e);
        FUN_0005f0d8(e);
        e = self->extra;
        if (e->IsAtEnd()) {
            FUN_00058fc0(e, -1);
            FUN_0005f110(e, 0.0f);
            e->step = 0.0f;
            self->extraOn = 0;
        }
    }
}
