/* HSTMATCH module=hstp_trans_main.prx start=0x00220f48 end=0x00222620 symbol=FUN_00220f48 lang=c++ rodata=0x002d9c9c */
/* Reconstruction by an AI agent: port of ai_habit_target_00212198.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the place across the court is worked out in a helper with an early return instead of a goto; exact match verified; names and types await human review. */
/* PlayerAI: where a computer player in doubles aims or stands. A habit is drawn from the fifteen odds of the AI
   parameters (habits 7 and up do nothing yet); each habit then picks its place from the ball, the opponent in front and
   the chance rolls of FUN_00210f9c. */
#pragma inline_depth(8)

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct AIParam {
    char pad000[0xa4];
    float straight;         /* 0x0a4 percent chance of no spread */
    short spread;           /* 0x0a8 */
    short spreadBehind;     /* 0x0aa */
    char pad0ac[0x10c - 0xac];
    signed char odds[15];   /* 0x10c percent chance of each habit */
};

struct PlayerAI {
    char pad000[0x144];
    int side;               /* 0x144 */
    char pad148[0x150 - 0x148];
    int unk150;
    char pad154[0x580 - 0x154];
    Vec4 pos;               /* 0x580 */
    char pad590[0x5a0 - 0x590];
    Vec4 dir;               /* 0x5a0 */
    char pad5b0[0x5bc - 0x5b0];
    int model;              /* 0x5bc */
    char pad5c0[0x7fc - 0x5c0];
    unsigned char hold;     /* 0x7fc */
    char pad7fd[0x8c4 - 0x7fd];
    int habit;              /* 0x8c4 */
    int step;               /* 0x8c8 */
    char pad8cc[0x8f0 - 0x8cc];
    Vec4 target;            /* 0x8f0 */
};

struct Rules {
    char pad00[0x45];
    unsigned char doubles;  /* 0x45 */
};

struct Game {
    char pad00[0x70];
    PlayerAI *player[2];    /* 0x70 */
};

extern "C" {
extern const char DAT_003978bc[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003978fc[];   /* source file name */
extern const char DAT_00397a44[];   /* "false" */
void FUN_002164c4(const char *format, ...);
extern Rules *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern float DAT_00397cdc;
extern float DAT_00397ce0;
extern float DAT_00397ce4;
extern float DAT_00397d28;
extern float DAT_002cfcb8;
extern float DAT_003ea4b4;
extern float DAT_003ea4bc;
unsigned FUN_0001342c(void);
int FUN_000aae88(PlayerAI *, Vec4 *);
AIParam *FUN_002248ac(PlayerAI *);
AIParam *FUN_0022492c(PlayerAI *);
const Vec4 *FUN_0009575c(int);
float fabsf(float);
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line); for (;;) {} } } while (0)

enum { HABIT_COUNT = 15 };

/* Court sizes in metres. */
#define SINGLES_HALF_WIDTH 4.1148f
#define DOUBLES_HALF_WIDTH 5.4863997f
#define SERVICE_LINE 6.4007998f
#define ALLEY_WIDTH 1.3716f

static inline float Max(const float &a, const float &b)
{
    return a > b ? a : b;
}

static inline float MaxI(const float &a, int b)
{
    return a > (float)b ? a : (float)b;
}

static inline float Rand01(void)
{
    return (float)((int)FUN_0001342c() & ~0x7ff) * 4.656613e-10f;
}

static inline float RandRange(float lo, float hi)
{
    return lo + (hi - lo) * 4.656613e-10f * (float)(int)(FUN_0001342c() & 0xfffff800);
}

/* Turns `x`, the half width of the court, into a place on side `sign`: the line itself or a random place short of it. */
static inline void SpreadAcross(PlayerAI *self, float sign, float &x)
{
    float m;

    if (sign != 0.0f) {
        m = Max(DAT_00397cdc, FUN_0022492c(self)->straight + FUN_002248ac(self)->straight);
        if (Rand01() < m * 0.01f) {
            x *= sign;
            return;
        }
    }
    if (FUN_000aae88(self, &self->pos) != 0)
        m = MaxI(DAT_00397ce0, FUN_0022492c(self)->spreadBehind + FUN_002248ac(self)->spreadBehind);
    else
        m = MaxI(DAT_00397ce4, FUN_0022492c(self)->spread + FUN_002248ac(self)->spread);
    x -= m * 0.01f;
    x *= 0.6666667f;
    x = sign * x + RandRange(-x * 0.5f, x * 0.5f);
}

/* The place across the court on side `sign` (FUN_00210f9c). */
static inline float RandomSpread(PlayerAI *self, float sign)
{
    float x;

    if (DAT_003e1e84->doubles)
        x = SINGLES_HALF_WIDTH;
    else
        x = DOUBLES_HALF_WIDTH;
    SpreadAcross(self, sign, x);
    return x;
}

/* Distance from the net: `t` from -1 (near) to 1 (far). */
static inline float Depth(float t)
{
    return 0.01f * DAT_003ea4b4 + 0.01f * DAT_003ea4bc * t;
}

static inline float RandomSide(void)
{
    return Rand01() < 0.5f ? 1.0f : -1.0f;
}

static inline float OtherSide(float x)
{
    return x < 0.0f ? 1.0f : -1.0f;
}

extern "C" void FUN_00220f48(PlayerAI *self)
{
    if (DAT_003e1e84->doubles) {
        if (self->habit == 0) {
            int roll = (int)(100.0f * Rand01());
            for (int i = 0; i < HABIT_COUNT; i++) {
                roll -= MaxI(DAT_00397d28, FUN_0022492c(self)->odds[i] + FUN_002248ac(self)->odds[i]);
                if (roll < 0) {
                    self->habit = i + 1;
                    self->step = 0;
                    break;
                }
            }
        }
        PlayerAI *other = DAT_003e19f0->player[self->side ^ 1];
        float x = self->dir.x * FUN_0009575c(other->model)->x;
        bool aim = false;
        switch (self->habit) {
        case 1:
            if (self->step == 0)
                self->step = 2;
            switch (self->step) {
            case 2:
                self->target.x = SINGLES_HALF_WIDTH * RandomSide();
                break;
            case 1:
                if (fabsf(x) > 1.0f)
                    self->target.x = RandomSpread(self, OtherSide(x));
                else
                    self->habit = 0;
                break;
            default:
                HST_ASSERT(false, DAT_00397a44, 4844);
                break;
            }
            break;
        case 2:
            if (self->step == 0)
                self->step = 2;
            switch (self->step) {
            case 2:
                self->target.x = RandomSpread(self, RandomSide());
                self->target.z = Depth(-1.0f);
                break;
            case 1:
                if (fabsf(other->pos.z) < SERVICE_LINE) {
                    self->target.x = RandomSpread(self, OtherSide(x));
                    if (fabsf(x) > 2.0f)
                        self->target.z = Depth(1.0f);
                    else if (fabsf(x) > 1.0f)
                        self->target.z = Depth(0.0f);
                    else
                        self->target.z = Depth(-1.0f);
                } else {
                    self->habit = 0;
                }
                break;
            default:
                HST_ASSERT(false, DAT_00397a44, 4889);
                break;
            }
            break;
        case 3:
            if (self->step == 0)
                self->step = 2;
            switch (self->step) {
            case 2:
                self->target.x = RandomSpread(self, RandomSide());
                self->target.z = Depth(-1.0f);
                break;
            case 1:
                if (fabsf(other->pos.z) < 2.5f + fabsf(DAT_002cfcb8)) {
                    self->target.x = RandomSpread(self, OtherSide(x));
                    self->target.z = Depth(1.0f);
                } else {
                    self->habit = 0;
                }
                break;
            default:
                HST_ASSERT(false, DAT_00397a44, 4923);
                break;
            }
            break;
        case 4:
            if (!FUN_000aae88(self, &self->pos)) {
                self->target.x = self->dir.x * FUN_0009575c(other->model)->x;
                self->target.z = self->dir.z * FUN_0009575c(other->model)->z;
                self->hold = 1;
                self->step = 2;
            } else {
                aim = true;
            }
            break;
        case 5:
            if (!FUN_000aae88(self, &self->pos)) {
                float sign = other->unk150 == 0 ? 1.0f : -1.0f;
                self->target.x = RandRange(x, SINGLES_HALF_WIDTH * sign);
                self->target.z = self->dir.z * FUN_0009575c(other->model)->z;
                self->hold = 1;
                self->step = 2;
            } else {
                aim = true;
            }
            break;
        case 6:
            if (!FUN_000aae88(self, &self->pos)) {
                if (self->step == 0) {
                    self->step = 3;
                } else if (self->step == 2) {
                    if (!(self->pos.x * x < 0.0f && fabsf(self->pos.x) > ALLEY_WIDTH && fabsf(x) > ALLEY_WIDTH))
                        self->step = 3;
                }
                switch (self->step) {
                case 3:
                    self->target.x = RandomSpread(self, RandomSide());
                    break;
                case 2:
                    self->target.x = SINGLES_HALF_WIDTH * OtherSide(x);
                    self->target.z = Depth(1.0f);
                    self->hold = 1;
                    break;
                case 1:
                    self->habit = 0;
                    self->hold = 0;
                    break;
                }
            } else {
                aim = true;
            }
            break;
        default:
            self->habit = 0;
            break;
        }
        if (aim) {
            self->target.x = RandomSpread(self, OtherSide(x));
            float roll = Rand01();
            float depth;
            if (roll < 0.33333334f)
                depth = 1.0f;
            else if (roll < 0.6666667f)
                depth = 0.0f;
            else
                depth = -1.0f;
            self->target.z = Depth(depth);
            self->step = 1;
        }
    }
}
