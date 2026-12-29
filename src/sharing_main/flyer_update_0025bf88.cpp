/* HSTMATCH module=hstp_trans_main.prx start=0x0025bf88 end=0x0025d078 symbol=FUN_0025bf88 lang=c++ data=0x003a46f4 helpers=FUN_001469e0@0x001469e0-0x00146eb4 */
/* Reconstruction by an AI agent: port of flyer_update_0024bd80.cpp from the other module, addresses taken from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the last track number is a plain int; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the dimming step 0x001469e0 in front, placed by helpers=, leaves the registers a0 to a3 reserved as in the retail file. The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* One frame of a court passer-by (runner, swallow, wolf, dolphin, jet ...): waits for a rally in which it may appear,
   then moves along its line or curve with its sound, and waits again at the end. */

#pragma inline_depth(8)

#include "hst/flyer.h"
#include "hst/ground_dim.h"

extern "C" void FUN_001469e0(DimGround *self) { DimStep(self); }

enum { GAME_MODE_7 = 7, PHASE_RALLY = 4, SCALE_POSE = 100 };

extern "C" {
extern Game *DAT_003e19f0;
extern Random *DAT_003e95e0;
extern char DAT_003eaad8[];
extern const Mat4 DAT_002d11a0;
extern const Mat4 DAT_002cc260;
extern float DAT_003a4630[];
extern int DAT_003a4664[];

Vec4 *FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *FUN_000224c0(Vec4 *, const Vec4 *, float);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_00022570(Vec4 *, const Mat4 *, const Vec4 *);
void FUN_000587ac(float, FlyerModel *, int, int);
void FUN_00059ac0(FlyerModel *, int, int);
void FUN_00059ba8(float, FlyerModel *, int);
void FUN_00059c1c(float, FlyerModel *, int);
void FUN_0005ff00(FlyerModel *, float);
void FUN_00059d68(FlyerModel *, int);
bool FUN_001c0010(void *, int);
int FUN_001c0984(void *, const char *);
void FUN_001c02ac(void *, int *, const Vec4 *, int, int);
void FUN_0025d078(Flyer *);
void FUN_000ec4d0(Mat4 *, const Mat4 *, const Mat4 &);
Mat4 FUN_00055d60(FlyerModel *, int);
void FUN_00055b64(FlyerModel *, const Mat4 *);
Mat4 FUN_0001d5e4(const Vec4 *);
void FUN_00059f10(FlyerModel *);
void FUN_00059e58(FlyerModel *);
void FUN_0005fec8(FlyerModel *);
void FUN_00055be8(FlyerModel *, const Vec4 *);
void FUN_0025bf88(Flyer *);
}

inline Curve::Curve() : basis(&DAT_002d11a0) {}

inline void Curve::SetRows(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    FUN_000ec4d0(&coefficients, basis, Mat4(from, to, start, end));
}

inline void Curve::SetEnds(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetRows(from, to, start, end);
}

inline void Curve::SetMore(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetEnds(from, to, start, end);
}

inline void Curve::Set(const Vec4 &from, const Vec4 &to, const Vec4 &start, const Vec4 &end)
{
    SetMore(from, to, start, end);
}

inline void Curve::Eval(Vec4 *out, float t) const
{
    Vec4 powers;
    powers.w = 1.0f;
    powers.z = t;
    powers.y = t * t;
    powers.x = powers.y * t;
    FUN_00022570(out, &coefficients, &powers);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { Vec4 r = a + b; a = r; return a; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline Vec4 operator/(const Vec4 &a, float s) { return a * (1.0f / s); }
inline Vec4 &operator*=(Vec4 &a, const Vec4 &b) { FUN_00022478(&a, &a, &b); return a; }

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    FUN_00022540(&r, &v);
    r.w = 0.0f;
    return r;
}

static inline int Rand(void)
{
    Random *g = DAT_003e95e0;
    unsigned s = g->seed * 0x343fd + 0x269ec3;
    g->seed = s;
    return (s >> 16) & 0x7fff;
}

static inline void SetLoop(FlyerModel *model, unsigned char loop)
{
    FUN_00059ac0(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(FlyerModel *model, float speed)
{
    FUN_00059ba8(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(FlyerModel *model)
{
    FUN_00059d68(model, -1);
    model->speedBefore = model->speed;
}

/* Keeps a sound playing at a place. */
static inline void FollowSound(int *sound, const char *name, const Vec4 *pos)
{
    if (!FUN_001c0010(DAT_003eaad8, *sound)) {
        *sound = FUN_001c0984(DAT_003eaad8, name);
        FUN_001c02ac(DAT_003eaad8, sound, pos, 0, 0);
    } else {
        FUN_001c02ac(DAT_003eaad8, sound, pos, 0, 0);
    }
}

static inline void Finish(Flyer *self)
{
    self->SetState(FLYER_WAIT);
    self->pos = self->from;
    FUN_00055be8(&self->model, &self->from);
}

void FUN_0025bf88(Flyer *self)
{
    switch (self->state) {
    case 0:
        self->SetState(FLYER_WAIT);
        break;
    case FLYER_WAIT: {
        int server = DAT_003e19f0->court->server;
        self->changed = 0;
        if ((self->kind == FLYER_DOLPHIN || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) && self->asked) {
            self->SetState(FLYER_RUN);
            self->waited = 0;
            self->frame = 0;
            self->asked = 0;
        }
        Game *game = DAT_003e19f0;
        if (game->court->phase == PHASE_RALLY && server != self->lastRally && game->player[server]->unk4e8 != 1) {
            self->lastRally = game->court->server;
            int chance = (int)(10000.0 * (0.00375 * self->waited));
            if (DAT_003e19f0->court->ballY < -2.5f && self->kind == FLYER_10)
                chance = 10000;
            else if (self->kind == FLYER_10)
                chance = 0;
            int roll = Rand() % 100000;
            if ((DAT_003e19f0->mode != GAME_MODE_7 && roll < chance)
                || (DAT_003e19f0->mode == GAME_MODE_7 && self->lastServe == DAT_003e19f0->match->serve)) {
                self->SetState(FLYER_RUN);
                self->waited = 0;
                self->frame = 0;
                if (DAT_003e19f0->mode != GAME_MODE_7)
                    self->lastServe = DAT_003e19f0->match->serve;
            }
        }
        break;
    }
    case FLYER_RUN: {
        Vec4 dir = self->to - self->from;
        dir = Normalize(dir);
        if (self->changed) {
            FUN_000587ac(0.0f, &self->model, 0, 0);
            SetSpeed(&self->model, 1.0f);
            if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
                || self->kind == FLYER_CREATURE || self->kind == FLYER_JET)
                SetLoop(&self->model, 0);
            else
                SetLoop(&self->model, 1);
            FUN_00059c1c(0.0f, &self->model, -1);
            FUN_0005ff00(&self->model, 0.0f);
            KeepSpeed(&self->model);
        }
        if (self->kind == FLYER_RUNNER) {
            FollowSound(&self->sound, "court_ranner", &self->pos);
        } else if (self->kind == FLYER_SWALLOW) {
            FollowSound(&self->sound, "court_swallow", &self->pos);
        } else if (self->kind == FLYER_FLYING) {
            if (self->changed)
                FollowSound(&self->sound, "court_flying1", &self->pos);
        } else if (self->kind == FLYER_WOLF) {
            if (self->changed) {
                int sound = FUN_001c0984(DAT_003eaad8, "court_wolf1");
                FUN_001c02ac(DAT_003eaad8, &sound, &self->pos, 0, 0);
            }
            FollowSound(&self->sound, "court_wolf2", &self->pos);
        }
        FUN_0025d078(self);
        if (self->kind == FLYER_SWALLOW || self->kind == FLYER_FLYING || self->kind == FLYER_0
            || self->kind == FLYER_10) {
            Curve curve;
            dir = self->to - self->from;
            dir.y = 4.0f;
            Vec4 start = Normalize(dir) * DAT_003a4630[self->kind];
            dir = self->to - self->from;
            dir.y = -4.0f;
            Vec4 end = Normalize(dir) * DAT_003a4630[self->kind];
            curve.Set(self->from, self->to, start, end);
            curve.Eval(&self->pos, (float)self->frame / (float)DAT_003a4664[self->kind]);
        } else if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
                   || self->kind == FLYER_10 || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) {
            if (self->kind == FLYER_DOLPHIN) {
                if (self->model.track[0].frame == 5.0f) {
                    int sound = FUN_001c0984(DAT_003eaad8, "court_dolphin1");
                    FUN_001c02ac(DAT_003eaad8, &sound, &FUN_00055d60(&self->model, self->bone[0]).r3, 0, 0);
                }
                if (self->model.track[0].frame == 44.0f) {
                    int sound = FUN_001c0984(DAT_003eaad8, "court_dolphin2");
                    FUN_001c02ac(DAT_003eaad8, &sound, &FUN_00055d60(&self->model, self->bone[1]).r3, 0, 0);
                }
                self->pos.x = 0.0f;
                self->pos.y = 0.0f;
                self->pos.z = 21.50769f;
                self->pos.w = 1.0f;
            } else {
                self->pos.x = 0.0f;
                self->pos.y = 0.0f;
                self->pos.z = 0.0f;
                self->pos.w = 1.0f;
            }
            if (self->kind == FLYER_CREATURE) {
                if (self->changed) {
                    int sound = FUN_001c0984(DAT_003eaad8, "creature_01");
                    FUN_001c02ac(DAT_003eaad8, &sound, &self->model.place.r3, 0, 0);
                }
            } else if (self->kind == FLYER_JET) {
                if (self->changed) {
                    int sound = FUN_001c0984(DAT_003eaad8, "court_jet");
                    FUN_001c02ac(DAT_003eaad8, &sound, &self->model.place.r3, 0, 0);
                }
            }
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            dir.w = 1.0f;
        } else {
            self->pos += dir * DAT_003a4630[self->kind] / 30.0f;
        }
        if (self->kind == FLYER_FLYING) {
            FUN_00055b64(&self->model, &DAT_002cc260);
            Mat4 m;
            m = FUN_0001d5e4(&dir);
            m.r3 = self->pos * (float)SCALE_POSE;
            m.r0 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
            m.r1 *= Vec4(1.0f, 1.0f, -1.0f, 1.0f);
            m.r2 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
            m.r3 *= Vec4(-1.0f, -1.0f, 1.0f, 1.0f);
            Mat4 pose = m;
            self->model.pose[self->poseA] = pose;
            Mat4 shadow = DAT_002cc260;
            shadow.r3 = self->pos * (float)SCALE_POSE;
            shadow.r3.x = -shadow.r3.x;
            shadow.r3.y = 10.0f;
            pose = shadow;
            self->model.pose[self->poseB] = pose;
            FUN_00059f10(&self->model);
        } else {
            Mat4 m;
            m = FUN_0001d5e4(&dir);
            m.r3 = self->pos;
            FUN_00055b64(&self->model, &m);
        }
        self->frame++;
        self->changed = 0;
        FUN_00059e58(&self->model);
        FUN_0005fec8(&self->model);
        if (self->kind == FLYER_DOLPHIN || self->kind == FLYER_3 || self->kind == FLYER_9
            || self->kind == FLYER_CREATURE || self->kind == FLYER_JET) {
            if (self->model.IsDone())
                Finish(self);
        } else if (DAT_003a4664[self->kind] < self->frame) {
            Finish(self);
        }
        break;
    }
    }
}
