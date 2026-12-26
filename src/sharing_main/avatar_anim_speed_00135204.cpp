/* HSTMATCH module=hstp_trans_main.prx start=0x00135204 end=0x001354c4 symbol=FUN_00135204 lang=c++ */
/* Reconstruction by an AI agent: port of avatar_anim_speed_00129f94.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/vec4_math.h"

enum { STATE_IDLE = 0, STATE_WALK = 4, STATE_RUN = 5, STATE_FALLEN = 12 };

struct Avatar {
    char pad000[0x190];
    int state;                  /* 0x190 */
    char pad194[0x1b0 - 0x194];
    Vec4 pos;                   /* 0x1b0 */
    Vec4 last_pos;              /* 0x1c0 */
    char pad1d0[0x250 - 0x1d0];
    int frames;                 /* 0x250 */
    char pad254[0x320 - 0x254];
    float walk_length;          /* 0x320 */
    float run_length;           /* 0x324 */
};

extern "C" {
extern float DAT_00381420;      /* 0.14: step from which the avatar runs */
extern float DAT_00381438;      /* 1.5: fastest animation */
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_000956c4(Avatar *, float speed, int);
void FUN_00095b04(Avatar *, int);
void FUN_0013671c(Avatar *, int, int, float);
void FUN_001367cc(Avatar *, int);
void FUN_00136840(Avatar *, int);
}

static inline float LengthSquared(const Vec4 &v) { return FUN_00022500(&v, &v); }
static inline float Length(const Vec4 &v) { return FUN_00022e6c(LengthSquared(v)); }
static inline const float &Min(const float &a, const float &b) { return a < b ? a : b; }

/* Fits the speed of the walk or run animation to the distance moved in this frame. */
extern "C" void FUN_00135204(Avatar *self)
{
    switch (self->state) {
    case STATE_IDLE:
        break;
    case STATE_WALK:
    case STATE_RUN: {
        Vec4 step = self->last_pos - self->pos;
        if (LengthSquared(step) > 0.00001f) {
            float speed;
            if (self->state == STATE_RUN)
                speed = Length(step) / self->run_length;
            else
                speed = Length(step) / self->walk_length;
            FUN_000956c4(self, Min(speed, DAT_00381438), -1);
        }
        FUN_00095b04(self, -1);
        break;
    }
    case STATE_FALLEN: {
        Vec4 step = self->last_pos - self->pos;
        float distance = LengthSquared(step);
        if (distance < 0.00001f) {
            FUN_0013671c(self, 1, 1, -1.0f);
        } else if (LengthSquared(step) < DAT_00381420 * DAT_00381420) {
            FUN_001367cc(self, 1);
            FUN_000956c4(self, Min(Length(step) / self->walk_length, DAT_00381438), -1);
        } else {
            FUN_00136840(self, 1);
            FUN_000956c4(self, Min(Length(step) / self->run_length, DAT_00381438), -1);
        }
        FUN_00095b04(self, -1);
        break;
    }
    }
    self->frames++;
}
