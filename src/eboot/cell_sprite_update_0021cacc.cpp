/* HSTMATCH module=EBOOT.BIN start=0x0021cacc end=0x0021cf48 symbol=FUN_0021cacc lang=c++ */
/* Reconstruction by an AI agent from the disassembly (sibling of ease_widgets_update_0021b800.cpp); exact match verified; names and types await human review. */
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
extern float DAT_002f0364;
extern float DAT_0034a180, DAT_0034a184, DAT_0034a190;
extern int DAT_002eff90, DAT_002eff94;
extern PadState *DAT_002cfc8c;
extern char DAT_0034179c[];
float FUN_000ede98(float, float, float, float);
float FUN_0000bd2c(float);
void FUN_00022498(Vec4 *, const Vec4 *, float);
void FUN_0021e25c(Gauge *, float, float);
void FUN_0021e20c(Gauge *, float);
int FUN_0021dc84(Gauge *);
void FUN_00103480(CellSprite *);
void FUN_000ffb3c(PaneItem *, int);
void FUN_001b1c44(void *, int);
void FUN_00103628(CellSprite *, int);
void FUN_00103128(CellSprite *);
}

static inline Vec4 Scale(const Vec4 &v, float s)
{
    Vec4 r;
    FUN_00022498(&r, &v, s);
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
extern "C" void FUN_0021cacc(CellSprite *self)
{
    if (self->unk64 >= 0) {
        for (int i = 0; i < 2; i++) {
            SpriteState *state = self->state[i];
            float x = state->x;
            float y = state->y;
            float alpha = state->unk78;
            if (self->unk64 < SPRITE_TIMER_EXIT) {
                x = FUN_000ede98(x, self->x, DAT_002f0364, EASE_EPS);
                y = FUN_000ede98(y, self->y, DAT_002f0364, EASE_EPS);
                alpha = FUN_000ede98(alpha, 1.0f, DAT_002f0364, EASE_EPS);
            } else {
                x = FUN_000ede98(x, -DAT_0034a180 + self->x, DAT_002f0364, EASE_EPS);
                y = FUN_000ede98(y, -DAT_0034a184 + self->y, DAT_002f0364, EASE_EPS);
                alpha = FUN_000ede98(alpha, DAT_0034a190, DAT_002f0364, EASE_EPS);
            }
            self->state[i]->x = FUN_0000bd2c(x);
            self->state[i]->y = FUN_0000bd2c(y);
            self->state[i]->unk78 = alpha;
            if (i == 0) {
                SetColor(self->target, (unsigned)(unsigned char)(int)(128.0f * alpha) << 24 | 0x131313);
                if (self->part != 0) {
                    float gx = FUN_0000bd2c(x);
                    float gy = FUN_0000bd2c(y);
                    FUN_0021e25c((Gauge *)self->part, gx, gy);
                    FUN_0021e20c((Gauge *)self->part, alpha);
                }
            }
        }
        FUN_00103480(self);
        if (self->unk64 >= DAT_002eff90 + 20 &&
            (self->part == 0 || (self->part != 0 && FUN_0021dc84((Gauge *)self->part))) && self->unkdc != 0) {
            FUN_000ffb3c(self->item, 0);
            if (DAT_002cfc8c->byte8b.st1 == 0) {
                FUN_001b1c44(DAT_0034179c, 3);
                self->unkdc = 0;
                self->unk64 = SPRITE_TIMER_EXIT;
            }
        } else {
            FUN_000ffb3c(self->item, 1);
            if (self->unk64 < DAT_002eff90 + 20 || self->unkdc == 0)
                self->unk64++;
        }
        if (self->unk64 >= DAT_002eff90 + 20 && self->part != 0) {
            ((Gauge *)self->part)->Update();
            if (!FUN_0021dc84((Gauge *)self->part))
                return;
        }
        if (self->unk64 >= DAT_002eff94) {
            FUN_00103628(self, 1);
            self->hidden = 1;
            self->unk64 = SPRITE_TIMER_OFF;
        }
    }
    FUN_00103128(self);
}
