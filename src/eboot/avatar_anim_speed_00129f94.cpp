/* HSTMATCH module=EBOOT.BIN start=0x00129f94 end=0x0012a254 symbol=FUN_00129f94 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern float DAT_002da3a0;      /* 0.14: step from which the avatar runs */
extern float DAT_002da3b8;      /* 1.5: fastest animation */
float FUN_000224d8(const Vec4 *, const Vec4 *);
float FUN_00022e44(float);
void FUN_000937a0(Avatar *, float speed, int);
void FUN_00093be0(Avatar *, int);
void FUN_0012b2b0(Avatar *, int, int, float);
void FUN_0012b360(Avatar *, int);
void FUN_0012b3d4(Avatar *, int);
}

static inline float LengthSquared(const Vec4 &v) { return FUN_000224d8(&v, &v); }
static inline float Length(const Vec4 &v) { return FUN_00022e44(LengthSquared(v)); }
static inline const float &Min(const float &a, const float &b) { return a < b ? a : b; }

/* Fits the speed of the walk or run animation to the distance moved in this frame. */
extern "C" void FUN_00129f94(Avatar *self)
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
            FUN_000937a0(self, Min(speed, DAT_002da3b8), -1);
        }
        FUN_00093be0(self, -1);
        break;
    }
    case STATE_FALLEN: {
        Vec4 step = self->last_pos - self->pos;
        float distance = LengthSquared(step);
        if (distance < 0.00001f) {
            FUN_0012b2b0(self, 1, 1, -1.0f);
        } else if (LengthSquared(step) < DAT_002da3a0 * DAT_002da3a0) {
            FUN_0012b360(self, 1);
            FUN_000937a0(self, Min(Length(step) / self->walk_length, DAT_002da3b8), -1);
        } else {
            FUN_0012b3d4(self, 1);
            FUN_000937a0(self, Min(Length(step) / self->run_length, DAT_002da3b8), -1);
        }
        FUN_00093be0(self, -1);
        break;
    }
    }
    self->frames++;
}
