/* HSTMATCH module=hstp_trans_main.prx start=0x0022c040 end=0x0022c4bc symbol=FUN_0022c040 lang=c++ */
/* Reconstruction by an AI agent: port of cell_sprite_update_0021cacc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/cell_sprite.h"
#include "hst/pad_state.h"

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct EaseTarget {
    char pad[0x118];
    unsigned color;      /* 0x118 */
    int pad11c;
    Vec4 light;          /* 0x120 the colour again, scaled */
};

/* Gauge that moves along with the sprite. */
struct Gauge {
    virtual void v0();
    virtual void v1();
    virtual void Update();
};

struct PaneItem;

enum { SPRITE_TIMER_OFF = -1, SPRITE_TIMER_EXIT = 100 };

#define EASE_EPS 0.01f

extern "C" {
extern float DAT_00398730;
extern float DAT_003f34b0, DAT_003f34b4, DAT_003f34c0;
extern int DAT_0039835c, DAT_00398360;
extern PadState *DAT_003751d4;
extern char DAT_003eaad8[];
float FUN_000f3560(float, float, float, float);
float FUN_0000bd44(float);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_0022d7d0(Gauge *, float, float);
void FUN_0022d780(Gauge *, float);
int FUN_0022d1f8(Gauge *);
void FUN_00108dac(CellSprite *);
void FUN_00105470(PaneItem *, int);
void FUN_001bfc3c(void *, int);
void FUN_00108f54(CellSprite *, int);
void FUN_00108a2c(CellSprite *);
}

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_000224c0(&r, &v, s);
    return r;
}

static inline void SetColor(EaseTarget *target, unsigned color)
{
    target->color = color;
    Vec4 v;
    v.x = (float)(color & 0xff);
    v.y = (float)(color >> 8 & 0xff);
    v.z = (float)(color >> 16 & 0xff);
    v.w = (float)(color >> 24 & 0xff);
    target->light = Scale(v, 0.008f);
}

/* Per-frame update: moves both states of the sprite to their place (or out of the picture), and starts the game when
   the button is pressed. */
extern "C" void FUN_0022c040(CellSprite *self)
{
    if (self->unk64 >= 0) {
        for (int i = 0; i < 2; i++) {
            SpriteState *state = self->state[i];
            float x = state->x;
            float y = state->y;
            float alpha = state->unk78;
            if (self->unk64 < SPRITE_TIMER_EXIT) {
                x = FUN_000f3560(x, self->x, DAT_00398730, EASE_EPS);
                y = FUN_000f3560(y, self->y, DAT_00398730, EASE_EPS);
                alpha = FUN_000f3560(alpha, 1.0f, DAT_00398730, EASE_EPS);
            } else {
                x = FUN_000f3560(x, -DAT_003f34b0 + self->x, DAT_00398730, EASE_EPS);
                y = FUN_000f3560(y, -DAT_003f34b4 + self->y, DAT_00398730, EASE_EPS);
                alpha = FUN_000f3560(alpha, DAT_003f34c0, DAT_00398730, EASE_EPS);
            }
            self->state[i]->x = FUN_0000bd44(x);
            self->state[i]->y = FUN_0000bd44(y);
            self->state[i]->unk78 = alpha;
            if (i == 0) {
                SetColor(self->target, (unsigned)(unsigned char)(int)(128.0f * alpha) << 24 | 0x131313);
                if (self->part != 0) {
                    float gx = FUN_0000bd44(x);
                    float gy = FUN_0000bd44(y);
                    FUN_0022d7d0((Gauge *)self->part, gx, gy);
                    FUN_0022d780((Gauge *)self->part, alpha);
                }
            }
        }
        FUN_00108dac(self);
        if (self->unk64 >= DAT_0039835c + 20 &&
            (self->part == 0 || (self->part != 0 && FUN_0022d1f8((Gauge *)self->part))) && self->unkdc != 0) {
            FUN_00105470(self->item, 0);
            if (DAT_003751d4->byte8b.st1 == 0) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                self->unkdc = 0;
                self->unk64 = SPRITE_TIMER_EXIT;
            }
        } else {
            FUN_00105470(self->item, 1);
            if (self->unk64 < DAT_0039835c + 20 || self->unkdc == 0)
                self->unk64++;
        }
        if (self->unk64 >= DAT_0039835c + 20 && self->part != 0) {
            ((Gauge *)self->part)->Update();
            if (!FUN_0022d1f8((Gauge *)self->part))
                return;
        }
        if (self->unk64 >= DAT_00398360) {
            FUN_00108f54(self, 1);
            self->hidden = 1;
            self->unk64 = SPRITE_TIMER_OFF;
        }
    }
    FUN_00108a2c(self);
}
