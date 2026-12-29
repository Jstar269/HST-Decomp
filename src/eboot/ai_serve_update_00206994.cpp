/* HSTMATCH module=EBOOT.BIN start=0x00206994 end=0x00207ae0 symbol=FUN_00206994 lang=c++ rodata=0x002c93fc */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): types of hst/player_ai.h, whose pad has the 64-byte aligned member of the game's pad record in place of an alignment of the whole class; exact match verified; names and types await human review. */
/* PlayerAI: the serve of a computer player. Walks to a place behind the base line, tosses the ball, draws the kind, the
   curve and the timing of the serve from the odds of the AI parameters and holds the stick until the ball is hit. */
#define Vec4Add FUN_00022418
#define Vec4Sub FUN_00022434
#define Vec4Mul FUN_00022450
#include "hst/player_ai.h"

struct ItemList;

extern "C" {
extern Rules *DAT_00338b44;
extern Game *DAT_003386b0;
extern ItemList *DAT_0033b460;
extern int DAT_002d4360;            /* frames the ball is looked at in advance */
extern const float DAT_002bfcd0;
extern float DAT_002ef768, DAT_002ef76c, DAT_002ef770, DAT_002ef774, DAT_002ef778, DAT_002ef77c, DAT_002ef780,
    DAT_002ef784, DAT_002ef788, DAT_002ef78c, DAT_002ef790, DAT_002ef794, DAT_002ef798, DAT_002ef79c, DAT_002ef7a0;
extern int DAT_002ef7a4, DAT_002ef7a8, DAT_002ef7ac, DAT_002ef7b0, DAT_002ef7b4, DAT_002ef7b8;
extern const float DAT_002ef7bc[3];
unsigned FUN_0001342c(void);
void FUN_00022518(Vec4 *out, const Vec4 *v);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
const Vec4 *FUN_00093838(Model *);
int FUN_00096c2c(PlayerAI *, int);
int FUN_00096d1c(PlayerAI *);
int FUN_00096d64(PlayerAI *);
void FUN_0009da90(PlayerAI *, AiPad *);
Vec4 FUN_000abc64(PlayerAI *, AiPad *, float *, float *);
void FUN_000ad6a0(PlayerAI *, float *, float *, float *, float *, int, int, const Vec4 &);
int FUN_000db93c(Rules *);
int FUN_0011a820(ItemList *);
void FUN_00214e4c(PlayerAI *, const Vec4 *, int);
void FUN_002150fc(PlayerAI *, AiPad *);
AIParam *FUN_00215a20(PlayerAI *);
AIParam *FUN_00215a58(PlayerAI *);
float fabsf(float);
}

enum { SERVE_WAIT, SERVE_WALK, SERVE_STAND, SERVE_CHOOSE, SERVE_HIT, SERVE_AFTER };
enum { SERVE_KINDS = 3 };

/* Court sizes in metres. */
#define SINGLES_HALF_WIDTH 4.1148f
#define DOUBLES_HALF_WIDTH 5.4863997f
#define BASE_LINE 11.8871994f

static inline float Max(const float &a, const float &b) { return a > b ? a : b; }
static inline const int &Min(const int &a, const int &b) { return a < b ? a : b; }
static inline float Clamp(const float &v, const float &lo, const float &hi)
{
    return v < lo ? lo : (!(v > hi) ? v : hi);
}

static inline float Rand01(void) { return 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800); }
static inline float Lerp(float a, float b, float t) { return a + t * (b - a); }
static inline int LerpInt(const int &a, const int &b, float t) { return (int)((float)a + t * (float)(b - a)); }

static inline float Total(const float *weights)
{
    float total = 0.0f;
    for (int i = 0; (unsigned)i < SERVE_KINDS; i++)
        total += weights[i];
    return total;
}

/* Draws one of the weights. */
static inline int Pick(const float *weights)
{
    float total = Total(weights);
    float roll = total * Rand01();
    int i;
    for (i = 0; (unsigned)i < SERVE_KINDS - 1; i++) {
        roll -= weights[i];
        if (roll < 0.0f)
            break;
    }
    return i;
}

static inline unsigned char HasKind1(PlayerAI *self) { return FUN_00096d1c(self); }
static inline unsigned char HasKind2(PlayerAI *self) { return FUN_00096d64(self); }
static inline unsigned char CanLob(PlayerAI *self) { return FUN_00096c2c(self, 8); }

static inline void Press(AiPad &pad, int kind)
{
    switch (kind) {
    case 0:
        pad.byte8b.st1 = 0;
        break;
    case 1:
        pad.byte8b.st2 = 0;
        break;
    case 2:
        pad.byte8b.st0 = 0;
        break;
    }
}

extern "C" void FUN_00206994(PlayerAI *self)
{
    AiPad pad;
    Game *game = DAT_003386b0;
    Ball *ball = game->ball;
    const Path &path = ball->track.path;
    switch (self->state) {
    case SERVE_WAIT:
        self->unk7fc = 0;
        self->voice = -1;
        self->unk804 = 0;
        self->judgeRate = 0.0f;
        self->judgeWait = 0;
        self->unk868 = 0;
        self->walking = 0;
        self->unk86a = 0;
        self->unk86b = 0;
        self->unk86c = 0;
        self->timing = 0.0f;
        self->stick.x = 0.0f;
        self->stick.y = 0.0f;
        self->stick.z = 0.0f;
        self->stick.w = 0.0f;
        self->standX = 0.0f;
        if (FUN_000db93c(DAT_00338b44)) {
            self->unk820 = 0;
            self->unk824 = 0;
            self->habit = 0.0f;
        }
        if (!FUN_0011a820(DAT_0033b460)) {
            self->timer = 15;
            self->state++;
        }
        break;
    case SERVE_WALK:
        if (--self->timer == 0) {
            int no = DAT_00338b44->serveNo;
            float weights[SERVE_KINDS] = {
                Max(DAT_002ef768, FUN_00215a58(self)->serve[no].stand[0] + FUN_00215a20(self)->serve[no].stand[0]),
                Max(DAT_002ef76c, FUN_00215a58(self)->serve[no].stand[1] + FUN_00215a20(self)->serve[no].stand[1]),
                Max(DAT_002ef770, FUN_00215a58(self)->serve[no].stand[2] + FUN_00215a20(self)->serve[no].stand[2]),
            };
            int place = Pick(weights);
            Vec4 to = self->pos;
            float width = DAT_00338b44->IsSingles() ? SINGLES_HALF_WIDTH : DOUBLES_HALF_WIDTH;
            float edge = DAT_002bfcd0;
            to.x = edge + (width - edge - edge) / 3.0f * ((float)place + Rand01());
            to.x *= (float)DAT_00338b44->serveSide;
            FUN_00214e4c(self, &to, 0);
            self->state++;
        }
        break;
    case SERVE_STAND:
        if (!self->walking) {
            self->standX = self->pos.x;
            self->timer = 15;
            self->state++;
        }
        break;
    case SERVE_CHOOSE:
        if (--self->timer > 0) {
            if (DAT_00338b44->IsSingles()) {
                PlayerAI *other = DAT_003386b0->player[self->side ^ 1];
                if (!other->active)
                    other = DAT_003386b0->player[(self->side ^ 1) + 2];
                float back = other->pos.z - -BASE_LINE;
                if (back > 0.0f) {
                    float shift = Clamp(back, DAT_002ef774, DAT_002ef778);
                    if (self->pos.x > 0.0f)
                        shift = -shift;
                    Vec4 to = self->pos;
                    to.x = self->standX + shift;
                    FUN_00214e4c(self, &to, 0);
                }
            }
        } else {
            int kind;
            self->walking = 0;
            {
                int no = DAT_00338b44->serveNo;
                float weights[SERVE_KINDS] = {
                    Max(DAT_002ef77c, FUN_00215a58(self)->serve[no].kind[0] + FUN_00215a20(self)->serve[no].kind[0]),
                    Max(DAT_002ef780, FUN_00215a58(self)->serve[no].kind[1] + FUN_00215a20(self)->serve[no].kind[1]),
                    Max(DAT_002ef784, FUN_00215a58(self)->serve[no].kind[2] + FUN_00215a20(self)->serve[no].kind[2]),
                };
                if (!HasKind1(self)) {
                    weights[0] += weights[1];
                    weights[1] = 0.0f;
                }
                if (!HasKind2(self) || !CanLob(self)) {
                    weights[0] += weights[2];
                    weights[2] = 0.0f;
                }
                float total = Total(weights);
                float roll = total * Rand01();
                roll -= weights[0];
                if (roll < 0.0f) {
                    kind = 0;
                    self->kind = kind;
                    pad.byte8b.st1 = 0;
                } else {
                    roll -= weights[1];
                    if (roll < 0.0f) {
                        kind = 1;
                        self->kind = kind;
                        pad.byte8b.st2 = 0;
                    } else {
                        kind = 2;
                        self->kind = kind;
                        pad.byte8b.st0 = 0;
                    }
                }
                if (kind == SERVE_KINDS)
                    break;
            }
            self->stick.x = 0.0f;
            self->stick.y = 0.0f;
            self->stick.z = 0.0f;
            self->stick.w = 0.0f;
            int no = DAT_00338b44->serveNo;
            float weights[SERVE_KINDS] = {
                Max(DAT_002ef788, FUN_00215a58(self)->serve[no].curve[0] + FUN_00215a20(self)->serve[no].curve[0]),
                Max(DAT_002ef78c, FUN_00215a58(self)->serve[no].curve[1] + FUN_00215a20(self)->serve[no].curve[1]),
                Max(DAT_002ef790, FUN_00215a58(self)->serve[no].curve[2] + FUN_00215a20(self)->serve[no].curve[2]),
            };
            switch (Pick(weights)) {
            case 0:
                self->stick.x = (float)DAT_00338b44->serveSide;
                break;
            case 1:
                self->stick.x = 0.0f;
                break;
            case 2:
                self->stick.x = -1.0f * (float)DAT_00338b44->serveSide;
                break;
            }
            switch (self->kind) {
            case 0:
                self->stick.z = Rand01() < 0.5f ? 0.0f : 1.0f;
                break;
            case 1:
                self->stick.z = Rand01() < 0.5f ? 0.0f : 1.0f;
                break;
            case 2:
                self->stick.z = 1.0f;
                break;
            }
            float late = Max(DAT_002ef794, FUN_00215a58(self)->serve[no].late + FUN_00215a20(self)->serve[no].late);
            self->late = Rand01() < 0.01f * late;
            float a, b, lo, hi;
            FUN_000ad6a0(self, &a, &b, &lo, &hi, kind, 1, Vec4(0.0f, 0.0f, 0.0f, 0.0f));
            float power = 0.01f * Max(DAT_002ef798, FUN_00215a58(self)->serve[no].power + FUN_00215a20(self)->serve[no].power);
            self->timing = Lerp(Lerp(lo, a, power), Lerp(hi, b, power), Rand01());
            self->state++;
        }
        break;
    case SERVE_HIT:
        if (ball->state == 3) {
            bool hit = false;
            int frame = ball->frame + DAT_002d4360;
            frame = Min(frame, (int)path.Size() - 1);
            float y = path.At(frame).pos.y;
            bool falling = y - path.At(frame - 1).pos.y < 0.0f;
            if (self->late == falling) {
                if (falling)
                    hit = y <= self->timing;
                else
                    hit = y >= self->timing;
            }
            if (hit) {
                PlayerAI *other = DAT_003386b0->player[self->side ^ 1];
                if (!other->active)
                    other = DAT_003386b0->player[(self->side ^ 1) + 2];
                float back = Clamp((fabsf(other->pos.z) - BASE_LINE) / -DOUBLES_HALF_WIDTH, DAT_002ef79c, DAT_002ef7a0);
                int away = LerpInt(DAT_002ef7a4, DAT_002ef7a8, back);
                int hard = LerpInt(DAT_002ef7ac, DAT_002ef7b0, back);
                int rest = LerpInt(DAT_002ef7b4, DAT_002ef7b8, back);
                if (!FUN_00096c2c(self, 8))
                    hard = 0;
                int roll = (int)((float)(away + hard + rest) * Rand01());
                bool aim = false;
                bool wide = false;
                roll -= away;
                if (roll < 0) {
                    aim = true;
                    wide = aim;
                } else {
                    roll -= hard;
                    if (roll < 0) {
                        self->kind = 2;
                        aim = true;
                        self->stick.z = 1.0f;
                    }
                }
                if (aim) {
                    float min = 3.4028235e38f;
                    float max = -3.4028235e38f;
                    int iMin = -1;
                    int iMax = -1;
                    Vec4 d = *FUN_00093838(other->model) * self->dir - self->pos;
                    d.y = 0.0f;
                    FUN_00022518(&d, &d);
                    d.w = 0.0f;
                    pad.stick = self->stick;
                    for (int i = 0; (unsigned)i < 3; i++) {
                        float x, z;
                        pad.stick.x = DAT_002ef7bc[i];
                        Vec4 e = FUN_000abc64(self, &pad, &x, &z) - self->pos;
                        e.y = 0.0f;
                        FUN_00022518(&e, &e);
                        e.w = 0.0f;
                        float dot = FUN_000224d8(&d, &e);
                        if (min > dot) {
                            min = dot;
                            iMin = i;
                        }
                        if (max < dot) {
                            max = dot;
                            iMax = i;
                        }
                    }
                    if (wide)
                        self->stick.x = DAT_002ef7bc[iMin];
                    else
                        self->stick.x = DAT_002ef7bc[iMax];
                }
                Press(pad, self->kind);
                pad.stick = self->stick;
                self->state++;
            }
        }
        break;
    case SERVE_AFTER:
        if (self->motion == 3 && self->step == 0)
            self->state = SERVE_WAIT;
        else
            pad.stick = self->stick;
        break;
    }
    FUN_002150fc(self, &pad);
    FUN_0009da90(self, &pad);
}
