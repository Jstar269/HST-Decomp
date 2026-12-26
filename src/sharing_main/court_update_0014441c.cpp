/* HSTMATCH module=hstp_trans_main.prx start=0x0014441c end=0x001469e0 symbol=FUN_0014441c lang=c++ data=0x00382cdc */
/* Reconstruction by an AI agent: port of court_update_00138dd0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `lastTrack` is volatile in the header, so each use reads it again. */
/* One frame of the court: the ground and the sounds, the start of all motions in the first frame, the lamps that light up
   in the evening, the props with their effects and sounds, the switches that hide things, and what a ball has hit. */
#include "hst/court_update.h"

#pragma inline_depth(8)

#define GAME DAT_003e19f0
#define CAMERA DAT_003da704
#define MODE_SCREEN DAT_003e1f60
#define MARKS DAT_003e95c4
#define SOUNDS DAT_003eaad8
#define SWITCHES DAT_0037c440
#define SCROLL_END DAT_00382cd4
#define PANEL_FRAME DAT_00382cd8
#define UNIT_MATRIX DAT_002cc260
#define VectorAdd FUN_00022440
#define VectorSubtract FUN_0002245c
#define VectorScale FUN_000224c0
#define VectorNormalize FUN_00022540
#define ModelSeek FUN_000587ac
#define ModelSetLoop FUN_00059ac0
#define ModelSetSpeed FUN_00059ba8
#define ModelSetFrame FUN_00059c1c
#define ModelKeepSpeed FUN_00059d68
#define ModelStep FUN_00059e58
#define ModelSelect FUN_0005fe20
#define ModelStepShown FUN_0005fec8
#define ModelSetShown FUN_0005ff00
#define BoneMatrix FUN_00055d60
#define EffectStart FUN_000d2350
#define EffectsClear FUN_00068cf4
#define GroundStartEffects FUN_0014cb30
#define FlareUpdate FUN_00212978
#define LampOn FUN_00100c0c
#define ScoreFlash FUN_00100be8
#define MarkAdd FUN_0013bd24
#define LitPush FUN_00147e58
#define MarksAppend FUN_0005505c
#define SoundStart FUN_001bfe84
#define SoundMove FUN_001c02d4
#define SoundPlace FUN_001c02ac
#define SoundPlay FUN_001c0984
#define SoundPlayNumber FUN_001c0ce8
#define SoundPlaying FUN_001c0010
#define SoundStop FUN_001c0018
#define DimmingStep FUN_001469e0
#define StringFormat FUN_000143b0

enum { GAME_MODE_7 = 7 };
enum { SWITCH_GALLERY = 4, SWITCH_THINGS = 8, SWITCH_UMPIRE = 0x2000 };
enum { PHASE_EVENING = 2, PHASE_NIGHT = 3 };
enum { STATE_REST, STATE_MOVING, STATE_DONE };
enum {
    PROP_WINDMILL = 1, PROP_2, PROP_PANEL, PROP_TRACTOR, PROP_CREATURE, PROP_CANNON, PROP_DRIVER, PROP_BASKET, PROP_SWITCH,
    PROP_COUNTER
};
enum { EFFECT_HIT = 515, EFFECT_PANEL = 540, EFFECT_2 = 554 };
enum { SOUND_EMITTER = 87, SOUND_LAMPS = 189, MARK_PROP = 200, DIM_FRAMES = 5 };

extern "C" {
extern Game *GAME;
extern Camera *CAMERA;
extern void *MODE_SCREEN;
extern void *MARKS;
extern char SOUNDS[];
extern unsigned SWITCHES;
extern float SCROLL_END;
extern int PANEL_FRAME;
extern const Mat4 UNIT_MATRIX;

Vec4 *VectorAdd(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *VectorSubtract(Vec4 *, const Vec4 *, const Vec4 *);
Vec4 *VectorScale(Vec4 *, const Vec4 *, float);
Vec4 *VectorNormalize(Vec4 *, const Vec4 *);
void ModelSeek(float, ActorModel *, int, int);
void ModelSetLoop(ActorModel *, int, int);
void ModelSetSpeed(float, ActorModel *, int);
void ModelSetFrame(float, ActorModel *, int);
void ModelKeepSpeed(ActorModel *, int);
void ModelStep(ActorModel *);
void ModelSelect(float, ActorModel *, int);
void ModelStepShown(ActorModel *);
void ModelSetShown(ActorModel *, float);
Mat4 BoneMatrix(ActorModel *, int);
void EffectStart(int, const Mat4 *, int, float, float, int, float);
void EffectsClear(int);
void GroundStartEffects(char *ground, int);
void FlareUpdate(LensFlare *);
void LampOn(void *, int, const Vec4 *);
void ScoreFlash(void *, int);
void MarkAdd(void *, const Vec4 *, int, ActorModel *, ActorModel *);
void LitPush(BitVec *, bool);
void MarksAppend(IntList *, const int *, Tag);
int SoundStart(char *, int sound, const Vec4 *, float, float, float, float, int);
void SoundMove(char *, int *handle, const Vec4 *, float, float, float, float, int, int, int);
void SoundPlace(char *, int *handle, const Vec4 *, int, int);
int SoundPlay(char *, const char *name);
int SoundPlayNumber(char *, int sound);
int SoundPlaying(char *, int handle);
void SoundStop(char *, int *handle);
void DimmingStep(CourtStage *);
int StringFormat(char *, const char *format, ...);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; VectorAdd(&r, &a, &b); return r; }
static inline void Subtract(Vec4 &to, const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    VectorSubtract(&r, &a, &b);
    to = r;
}
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; VectorScale(&r, &a, s); return r; }

static inline Vec4 Normalize(const Vec4 &v)
{
    Vec4 r;
    VectorNormalize(&r, &v);
    r.w = 0.0f;
    return r;
}

static inline void SetLoop(ActorModel *model, unsigned char loop)
{
    ModelSetLoop(model, loop, -1);
    model->loop = loop;
}

static inline void SetSpeed(ActorModel *model, float speed)
{
    ModelSetSpeed(speed, model, -1);
    model->speed = speed;
}

static inline void KeepSpeed(ActorModel *model)
{
    ModelKeepSpeed(model, -1);
    model->speedBefore = model->speed;
}

static inline void SetFrame(ActorModel *model, float frame)
{
    ModelSetFrame(frame, model, -1);
    ModelSetShown(model, frame);
}

static inline void Step(ActorModel *model)
{
    ModelStep(model);
    ModelStepShown(model);
}

/* A track of the model has a speed. */
static inline bool IsMoving(const ActorModel *model)
{
    int i = model->firstTrack;
    int last = model->lastTrack;
    for (; i <= last; i++) {
        if (model->track[i].speed != 0.0f)
            return true;
    }
    return false;
}

static inline void StopSound(int *handle)
{
    if (SoundPlaying(SOUNDS, *handle))
        SoundStop(SOUNDS, handle);
}

static inline void PushMark(IntList &list, const int &value, Tag)
{
    if (list.size < list.capacity) {
        list.size++;
        list.data[list.size - 1] = value;
    } else {
        MarksAppend(&list, &value, Tag());
    }
}

/* Takes some light away, down to a lower limit. */
static inline void Darken(LightColor &color)
{
    color.x -= 0.2f;
    color.y -= 0.2f;
    color.z -= 0.2f;
    if (color.z <= 0.3f) {
        color.x = 0.3f;
        color.y = 0.3f;
        color.z = 0.3f;
    }
}

/* All tracks of the motion have run to their ends. */
static inline bool IsDone(const ActorModel *model)
{
    int i = model->firstTrack;
    int last = model->lastTrack;
    for (; i <= last; i++) {
        if (model->track[i].frame < (model->track[i].motion != 0 ? (*model->track[i].motion)->length : 0.0f))
            return false;
    }
    return true;
}

/* The lamp is on. */
static inline bool IsLit(CourtStage *self, int i)
{
    BitIt bit = self->lit.at(i);
    return (*bit.p & bit.mask) != 0;
}

extern "C" void FUN_0014441c(CourtStage *self)
{
    if (self->scrolls) {
        ModelStepShown(self->model);
        ActorModel *model = self->model;
        float frame = model->shownFrame;
        frame += 1.0f;
        if (frame >= SCROLL_END)
            frame -= SCROLL_END;
        model->shownFrame = frame;
    }
    if (self->animated) {
        ModelSelect(0.0f, self->model, 0);
        self->model->loop = 1;
        self->model->speed = 1.0f;
        self->model->speedBefore = self->model->speed;
    }
    if (self->animated) {
        self->model->speedBefore = self->model->speed;
        ModelStepShown(self->model);
    }
    if (!self->unk141e)
        FlareUpdate(self->flare);

    if (self->active) {
        for (int i = 0; i < self->emitters.size(); i++) {
            if (self->emitters[i].waiting) {
                if (self->emitters[i].frame == 0) {
                    self->emitters[i].wait = self->soundRows[self->emitters[i].row].waitMin
                                             + self->random.Below(self->soundRows[self->emitters[i].row].waitMax,
                                                                  self->soundRows[self->emitters[i].row].waitMin);
                }
                if (self->emitters[i].frame == self->emitters[i].wait || self->soundRows[self->emitters[i].row].always) {
                    const SoundRow &row = self->soundRows[self->emitters[i].row];
                    self->emitters[i].handle
                        = SoundStart(SOUNDS, row.sound + SOUND_EMITTER, &self->emitters[i].pos, row.nearRange, row.farRange, 0.0f,
                                     self->emitters[i].volume, 0);
                    self->emitters[i].waiting = 0;
                    self->emitters[i].played = 1;
                    self->emitters[i].frame = 0;
                } else {
                    self->emitters[i].frame++;
                }
            } else if (!SoundPlaying(SOUNDS, self->emitters[i].handle)) {
                if (self->emitters[i].played < self->soundRows[self->emitters[i].row].repeats) {
                    self->emitters[i].handle = SoundStart(SOUNDS, self->soundRows[self->emitters[i].row].sound + SOUND_EMITTER, &self->emitters[i].pos, self->soundRows[self->emitters[i].row].nearRange,
                                                self->soundRows[self->emitters[i].row].farRange, 0.0f, self->emitters[i].volume, 0);
                    self->emitters[i].played++;
                } else {
                    self->emitters[i].waiting = 1;
                }
            } else {
                SoundMove(SOUNDS, &self->emitters[i].handle, &self->emitters[i].pos, self->soundRows[self->emitters[i].row].nearRange, self->soundRows[self->emitters[i].row].farRange, 0.0f, self->emitters[i].volume, 0, 0, 0);
            }
        }
    }

    if (!self->started) {
        for (int i = 0; i < self->parts.size(); i++) {
            self->parts[i]->loop = 1;
            ModelSelect(0.0f, self->parts[i], self->phase);
            self->parts[i]->speedBefore = self->parts[i]->speed;
        }
        for (int i = 0; i < self->scenery.size(); i++) {
            if (self->scenery[i]->loaded) {
                ModelSeek(0.0f, &self->scenery[i]->model, 0, 0);
                SetLoop(&self->scenery[i]->model, 1);
                SetSpeed(&self->scenery[i]->model, 1.0f);
                KeepSpeed(&self->scenery[i]->model);
            }
        }
        for (int i = 0; i < self->people.size(); i++) {
            if (self->people[i]->loaded) {
                ModelSeek(0.0f, &self->people[i]->model, 0, 0);
                SetLoop(&self->people[i]->model, 1);
                SetSpeed(&self->people[i]->model, 1.0f);
                KeepSpeed(&self->people[i]->model);
            }
        }
        for (int i = 0; i < self->props.size(); i++) {
            CourtProp *prop = self->props[i];
            ActorModel *model = &prop->model;
            if (prop->loaded && !IsMoving(model) && prop->kind != PROP_TRACTOR && prop->kind != PROP_CREATURE) {
                ModelSeek(0.0f, model, 0, 0);
                SetLoop(model, 1);
                SetSpeed(model, 1.0f);
                KeepSpeed(model);
            }
            prop->state = STATE_REST;
            prop->unk445 = 0;
            prop->unk446 = 0;
        }
        for (int i = 0; i < self->propShadows.size(); i++) {
            CourtProp *prop = self->props[i];
            PropShadow *shadow = self->propShadows[i];
            if (shadow->loaded && !IsMoving(shadow->model) && prop->kind != PROP_TRACTOR && prop->kind != PROP_CREATURE) {
                ModelSeek(0.0f, shadow->model, 0, 0);
                SetLoop(shadow->model, 1);
                SetSpeed(shadow->model, 1.0f);
                KeepSpeed(shadow->model);
            }
        }
        self->lit.size = 0;
        for (int i = 0; i < self->lamps.size(); i++)
            LitPush(&self->lit, false);
    }

    if (!self->effectsReady) {
        EffectsClear(GAME->effects->particles);
        GroundStartEffects(self->ground, GAME->effects->particles);
        self->effectsReady = 1;
    }
    for (int i = 0; i < self->parts.size(); i++) {
        self->parts[i]->speedBefore = self->parts[i]->speed;
        ModelSelect(0.0f, self->parts[i], self->phase);
        ModelStepShown(self->parts[i]);
    }

    if (self->lampsChange && self->showGallery) {
        int lit = 0;
        if (self->phase == PHASE_NIGHT && self->lamps.size() != 0 && !SoundPlaying(SOUNDS, self->lampSound))
            self->lampSound = SoundPlayNumber(SOUNDS, SOUND_LAMPS);
        for (int i = 0; i < self->lamps.size(); i++) {
            if (self->phase == PHASE_NIGHT) {
                LampOn(MODE_SCREEN, 0, &self->lamps[i]);
            } else if (self->phase == PHASE_EVENING) {
                if (self->random.Below(20) == 0 && IsLit(self, i) == false) {
                    LampOn(MODE_SCREEN, 3, &self->lamps[i]);
                    self->lit.at(i) = true;
                }
                if (IsLit(self, i))
                    lit++;
            }
        }
        if (self->phase == PHASE_EVENING && lit == self->lit.size)
            self->lampsChange = 0;
    } else {
        StopSound(&self->lampSound);
    }

    for (int i = 0; i < self->scenery.size(); i++) {
        if (self->scenery[i]->loaded)
            Step(&self->scenery[i]->model);
    }
    for (int i = 0; i < self->people.size(); i++) {
        if (self->people[i]->loaded)
            Step(&self->people[i]->model);
    }

    int particles = GAME->effects->particles;
    for (int i = 0; i < self->props.size(); i++) {
        Mat4 m = UNIT_MATRIX;
        CourtProp *prop = self->props[i];
        ActorModel *model = &prop->model;
        ActorModel *after = &prop->after;
        if (prop->loaded && prop->kind != PROP_COUNTER)
            Step(model);
        if (prop->kind == PROP_TRACTOR
            && (prop->state == STATE_MOVING || (prop->state == STATE_DONE && !prop->hit))) {
            m.r3 = BoneMatrix(model, prop->joint[0]).r3;
            if (self->frame % 5 == 0)
                EffectStart(particles, &m, 525, 3500.0f, 1.0f, 1, 0.0f);
            if (!SoundPlaying(SOUNDS, self->propSound) && self->active) {
                self->propSound = SoundPlay(SOUNDS, "court_tractor1");
                SoundPlace(SOUNDS, &self->propSound, &m.r3, 0, 0);
            } else if (SoundPlaying(SOUNDS, self->propSound) && !self->active) {
                SoundStop(SOUNDS, &self->propSound);
            }
        } else if (prop->kind == PROP_TRACTOR && prop->state == STATE_DONE && prop->hit == 1) {
            m.r3 = BoneMatrix(after, prop->joint[1]).r3;
            if (self->frame % 5 == 0)
                EffectStart(particles, &m, 539, 3500.0f, 1.0f, 1, 0.0f);
            m.r3 = BoneMatrix(after, prop->joint[2]).r3;
            if (self->frame % 5 == 0)
                EffectStart(particles, &m, 539, 3500.0f, 1.0f, 1, 0.0f);
            m.r3 = BoneMatrix(after, prop->joint[3]).r3;
            int frame = (int)after->track[0].frame;
            if (frame == 85) {
                StopSound(&self->propSound2);
                EffectStart(particles, &m, 536, 3500.0f, 1.0f, 1, 0.0f);
                int sound = SoundPlay(SOUNDS, "court_Tractor");
                SoundPlace(SOUNDS, &sound, &m.r3, 0, 0);
            } else if (frame < 85) {
                if (!SoundPlaying(SOUNDS, self->propSound2)) {
                    StopSound(&self->propSound);
                    self->propSound2 = SoundPlay(SOUNDS, "court_tractor2");
                    SoundPlace(SOUNDS, &self->propSound2, &m.r3, 0, 0);
                }
            }
        } else if (prop->kind == PROP_CREATURE
                   && (prop->state == STATE_MOVING || (prop->state == STATE_DONE && !prop->hit))) {
            m.r3 = prop->home.r3;
            if (!SoundPlaying(SOUNDS, self->propSound) && self->active) {
                self->propSound = SoundPlay(SOUNDS, "creature_00");
                SoundPlace(SOUNDS, &self->propSound, &m.r3, 0, 0);
            } else if (SoundPlaying(SOUNDS, self->propSound) && !self->active) {
                SoundStop(SOUNDS, &self->propSound);
            }
        } else if (prop->kind == PROP_CREATURE && prop->state == STATE_DONE && prop->hit == 1) {
            m.r3 = prop->home.r3;
            if (!SoundPlaying(SOUNDS, self->propSound2)) {
                StopSound(&self->propSound);
                self->propSound2 = SoundPlay(SOUNDS, "court_heli");
                SoundPlace(SOUNDS, &self->propSound2, &m.r3, 0, 0);
            }
        } else if (prop->kind == PROP_CANNON && prop->state == STATE_MOVING) {
            m.r3 = BoneMatrix(after, prop->joint[0]).r3;
            int frame = (int)after->track[0].frame;
            if (frame == 4) {
                EffectStart(particles, &m, 532, 3500.0f, 1.0f, 1, 0.0f);
                if (!SoundPlaying(SOUNDS, self->propSound)) {
                    self->propSound = SoundPlay(SOUNDS, "court_cannon1");
                    self->propSound2 = SoundPlay(SOUNDS, "ball_normal");
                    SoundPlace(SOUNDS, &self->propSound, &m.r3, 0, 0);
                    SoundPlace(SOUNDS, &self->propSound2, &m.r3, 0, 0);
                }
            }
            if (prop->hit && frame >= 4 && frame < 48) {
                m.r3 = BoneMatrix(after, prop->joint[1]).r3;
                EffectStart(particles, &m, 541, 3500.0f, 1.0f, 1, 0.0f);
            }
        } else if (prop->kind == PROP_BASKET && prop->hit == 1) {
            m.r3 = BoneMatrix(after, prop->joint[0]).r3;
            if ((int)after->track[0].frame == 35) {
                EffectStart(particles, &m, 558, 3500.0f, 1.0f, 1, 0.0f);
                int sound = SoundPlay(SOUNDS, "court_basket");
                SoundPlace(SOUNDS, &sound, &m.r3, 0, 0);
            }
        } else if (prop->kind == PROP_PANEL && prop->state == STATE_MOVING) {
            if ((int)after->track[0].frame == PANEL_FRAME) {
                char name[256];
                StringFormat(name, "court_panel%02d", prop->number);
                SoundPlay(SOUNDS, name);
            }
        }
    }

    for (int i = 0; i < self->propShadows.size(); i++) {
        if (self->propShadows[i]->loaded)
            Step(self->propShadows[i]->model);
    }
    self->started = 1;

    if ((SWITCHES & SWITCH_GALLERY) && self->showGallery) {
        for (int i = 0; i < self->gallery.size(); i++)
            self->gallery[i]->shown = 1;
    } else {
        for (int i = 0; i < self->gallery.size(); i++)
            self->gallery[i]->shown = 0;
    }
    if ((SWITCHES & SWITCH_THINGS) && self->showThings) {
        for (int i = 0; i < self->walkers.size(); i++)
            self->walkers[i]->shown = 1;
        for (int i = 0; i < self->walkerShadows.size(); i++)
            self->walkerShadows[i]->shown = 1;
        for (int i = 0; i < self->areas.size(); i++)
            self->areas[i]->shown = 1;
        for (int i = 0; i < self->gimmicks.size(); i++)
            self->gimmicks[i]->shown = 1;
    } else {
        for (int i = 0; i < self->walkers.size(); i++)
            self->walkers[i]->shown = 0;
        for (int i = 0; i < self->walkerShadows.size(); i++)
            self->walkerShadows[i]->shown = 0;
        for (int i = 0; i < self->areas.size(); i++)
            self->areas[i]->shown = 0;
        for (int i = 0; i < self->gimmicks.size(); i++)
            self->gimmicks[i]->shown = 0;
    }
    if (SWITCHES & SWITCH_UMPIRE) {
        if (self->umpire)
            self->umpire->shown = 1;
    } else {
        if (self->umpire)
            self->umpire->shown = 0;
    }

    if (GAME->mode != GAME_MODE_7 && GAME->match->serve == 0) {
        self->marks.clear();
        for (int i = 0; i < self->props.size(); i++) {
            CourtProp *prop = self->props[i];
            ActorModel *model = &prop->model;
            if (prop->loaded)
                PushMark(self->marks, (int)model->track[0].time, Tag());
        }
    }

    Vec4 ball = GAME->court->ballPos;
    for (int i = 0; i < self->props.size(); i++) {
        Mat4 m = UNIT_MATRIX;
        CourtProp *prop = self->props[i];
        PropShadow *shadow = self->propShadows[i];
        ActorModel *model = &prop->model;
        ActorModel *after = &prop->after;
        if (prop->solid) {
            Hit hit = GAME->court->hit;
            if (hit.model == shadow->model && !prop->hit) {
                if ((unsigned)prop->state < 3) {
                    /* Between the ball and the camera, a little in front of the ball. */
                    Vec4 dir;
                    Subtract(dir, CAMERA->eye, ball);
                    dir = Normalize(dir);
                    m.r3 = ball + dir * 0.3f;
                    int effect;
                    if (prop->kind == PROP_PANEL)
                        effect = EFFECT_PANEL;
                    else if (prop->kind == PROP_2)
                        effect = EFFECT_2;
                    else
                        effect = EFFECT_HIT;
                    if (self->firstHit) {
                        EffectStart(particles, &m, effect, 3500.0f, 1.0f, 1, 0.0f);
                        ScoreFlash(MODE_SCREEN, 0);
                        self->firstHit = 0;
                    }
                    MarkAdd(MARKS, &model->place.r3, prop->kind + MARK_PROP, model, after);
                    if ((prop->kind == PROP_TRACTOR || prop->kind == PROP_CREATURE) && prop->state == STATE_REST) {
                        ModelSeek(0.0f, model, 0, 0);
                        SetLoop(model, 1);
                        SetSpeed(model, 1.0f);
                        KeepSpeed(model);
                        prop->state = STATE_MOVING;
                        self->hits = 1;
                    } else {
                        prop->hit = 1;
                        ModelSeek(0.0f, after, 0, 0);
                        SetFrame(after, 0.0f);
                        SetSpeed(after, 1.0f);
                        if (prop->kind == PROP_DRIVER) {
                            ModelSelect(0.0f, after, 0);
                            after->speed = 1.0f;
                            SetLoop(after, 1);
                            StopSound(&self->propSound);
                            self->propSound = SoundPlay(SOUNDS, "court_driver");
                        }
                        KeepSpeed(after);
                        if (prop->kind == PROP_TRACTOR || prop->kind == PROP_CREATURE)
                            prop->state = STATE_DONE;
                        else
                            prop->state = STATE_MOVING;
                    }
                    self->changed = 1;
                }
            } else if (!self->dimmed && hit.model == shadow->model && prop->hit && prop->kind == PROP_SWITCH) {
                self->dimming = 1;
                prop->hit = 0;
                prop->state = STATE_REST;
                self->switched = 1;
                self->dimmed = 1;
                self->dimFrame = -DIM_FRAMES;
                self->changed = 1;
                SoundPlay(SOUNDS, "court_switch");
            }
            if (prop->hit && !IsDone(after)) {
                Step(after);
            } else if (prop->hit && IsDone(after) && prop->state == STATE_MOVING && prop->kind == PROP_WINDMILL) {
                prop->state = STATE_DONE;
                Darken(self->light[0].ambient);
                Darken(self->light[2].ambient);
            } else if (!self->dimmed && prop->hit && IsDone(after) && prop->state == STATE_MOVING
                       && prop->kind == PROP_SWITCH) {
                prop->state = STATE_DONE;
                self->savedLight = self->light[0];
                self->dimFrame = DIM_FRAMES;
                self->dimming = 1;
                self->switched = 1;
                self->dimmed = 1;
                self->changed = 1;
                SoundPlay(SOUNDS, "court_switch");
            }
        } else if (prop->kind == PROP_COUNTER) {
            Hit hit = GAME->court->hit;
            if (!self->dimmed && hit.model == shadow->model) {
                Mat4 place = UNIT_MATRIX;
                Vec4 dir;
                Subtract(dir, CAMERA->eye, ball);
                dir = Normalize(dir);
                place.r3 = ball + dir * 0.3f;
                EffectStart(particles, &place, EFFECT_HIT, 3500.0f, 1.0f, 1, 0.0f);
                ModelSeek(0.0f, model, 0, 0);
                SetLoop(model, 1);
                SetSpeed(model, 1.0f);
                prop->state++;
                SetFrame(model, (float)prop->state);
                prop->unk446 = 1;
                prop->unk445 = 1;
                self->changed = 1;
            }
        } else {
            Hit hit = GAME->court->hit;
            if (hit.model == shadow->model) {
                Mat4 place = UNIT_MATRIX;
                Vec4 dir;
                Subtract(dir, CAMERA->eye, ball);
                dir = Normalize(dir);
                place.r3 = ball + dir * 0.3f;
                EffectStart(particles, &place, EFFECT_HIT, 3500.0f, 1.0f, 1, 0.0f);
                ScoreFlash(MODE_SCREEN, 0);
            }
        }
    }
    self->frame++;
    if (self->dimming)
        DimmingStep(self);
}
