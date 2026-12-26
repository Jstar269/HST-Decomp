/* HSTMATCH module=EBOOT.BIN start=0x00223144 end=0x00223740 symbol=FUN_00223144 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (screen of prize_display_setup_00222bb8.cpp, shown test as in timer_threshold_check_00222b48.c); exact match verified; names and types await human review. */
#include "hst/pad_state.h"
#include "hst/prize_display.h"

typedef unsigned char u8;

/* The pane with the text, which can be hidden. */
struct PrizeText {
    virtual void v0();
    virtual void Hide(bool on);
};

struct PrizeArea { int x, y, w, h; };

struct PrizeSprite {
    unsigned char shown;                /* 0x00 */
    char pad01[0x30 - 1];
};

/* Sprites that appear in an area (record of fade_records_step_00221f84.cpp). */
struct PrizeSprites {
    void *sprite;                       /* 0x00 */
    PrizeArea area;                     /* 0x04 */
    char pad14[0x20 - 0x14];
    PrizeSprite item[PRIZE_ROW_COUNT];  /* 0x20 */
};

extern "C" {
float fabsf(float);
extern PadState *DAT_002cfc8c;
extern int DAT_002eff90;
extern int DAT_002eff94;
extern float DAT_002f0f44;              /* 0.2f */
extern float DAT_002f0f48;              /* 20.0f */
extern int DAT_002f1000;
extern int DAT_002f1004;
extern char DAT_0034179c[];
extern PrizeSprites *DAT_0034a268;
extern PrizeSprites *DAT_0034a26c;
extern float DAT_0034a280;
float FUN_000ede98(float, float, float, float);
void FUN_000ffb3c(void *, int);
void FUN_00103128(PrizeDisplay *);
void FUN_00103480(PrizeDisplay *);
void FUN_00103628(PrizeDisplay *, int);
void FUN_001b1c44(void *, int);
int FUN_001b1f7c(void *, int);
void FUN_00221ac0(PrizeSprites *, int);
void FUN_00221f84(PrizeSprites *);
void FUN_00222134(PrizeSprites *, int);
void FUN_002223fc(PrizeSprites *);
void FUN_00222f58(PrizeDisplay *);
void FUN_002261f8(PrizeArea *, const int *, const int *, const int *, const int *);
}

static inline void SetArea(PrizeSprites *sprites, int x0, int y0, int x1, int y1)
{
    int w = x1 - x0;
    int h = y1 - y0;
    FUN_002261f8(&sprites->area, &x0, &y0, &w, &h);
}

static inline void ClearRows(PrizeSprites *sprites)
{
    int n;
    for (n = 0; n < PRIZE_ROW_COUNT; n++)
        sprites->item[n].shown = 0;
}

static inline int Shift(short v, float by) { return (int)((float)v + by); }

/* Sets a rectangle to the flash's place, scaled about its centre. */
static inline void SetScaledBox(PrizeFrame *f, const PrizeDisplay *d, float scale)
{
    float cx = (d->flash_x0 + d->flash_x1) / 2.0f;
    float cy = (d->flash_y0 + d->flash_y1) / 2.0f;
    float w = (d->flash_x1 - d->flash_x0) / 2.0f;
    float h = (d->flash_y1 - d->flash_y0) / 2.0f;
    scale = fabsf(scale);
    w *= scale;
    h *= scale;
    f->x0 = (int)(cx - w);
    f->y0 = (int)(cy - h);
    f->x1 = (int)(cx + w);
    f->y1 = (int)(cy + h);
}

static inline int IsShown(const PrizeDisplay *self)
{
    int res = 0;
    int ok = 0;
    if (self->state >= 0 && (float)self->state >= (float)DAT_002eff90 + DAT_002f0f48 + 20.0f)
        ok = 1;
    if (ok != 0 && self->active != 0)
        res = 1;
    return res;
}

/* One frame of the prize display. */
extern "C" void FUN_00223144(PrizeDisplay *self)
{
    if (self->unk64 >= 0 && !FUN_001b1f7c(DAT_0034179c, self->unk64))
        self->unk64 = -1;
    if (self->state >= 0) {
        float scale = self->panes[0]->scale;
        if (self->state < 100)
            scale = FUN_000ede98(scale, 1.0f, DAT_002f0f44, 0.01f);
        else
            scale = FUN_000ede98(scale, DAT_0034a280, DAT_002f0f44, 0.01f);
        for (int i = 0; i < PRIZE_PANE_COUNT; i++) {
            if (self->panes[i])
                self->panes[i]->scale = scale;
        }
        FUN_00103480(self);
        if ((float)self->state == (float)DAT_002eff90 + DAT_002f0f48) {
            PrizeFrame *f = self->area1;
            SetArea(DAT_0034a268, Shift(f->x0, self->base_x), Shift(f->y0, self->base_y), Shift(f->x1, self->base_x),
                    Shift(f->y1, self->base_y));
            ClearRows(DAT_0034a268);
            FUN_00221ac0(DAT_0034a268, DAT_002f1000);
            if (self->alt_layout) {
                PrizeFrame *g = self->area2;
                SetArea(DAT_0034a26c, Shift(g->x0, self->base_x), Shift(g->y0, self->base_y), Shift(g->x1, self->base_x),
                    Shift(g->y1, self->base_y));
                ClearRows(DAT_0034a26c);
                FUN_00222134(DAT_0034a26c, DAT_002f1004);
            }
            FUN_000ffb3c(self->flash, 0);
            self->flash->color = 0xffffffff;
        }
        if ((float)self->state >= (float)DAT_002eff90 + DAT_002f0f48) {
            float t = (float)self->state - ((float)DAT_002eff90 + DAT_002f0f48);
            PrizeFrame *flash = self->flash;
            if (t < 10.0f) {
                t = t / 10.0f;
                float alpha = 128.0f - 128.0f * t;
                SetScaledBox(flash, self, 1.0f + 0.3f * t);
                flash->color = (flash->color & 0xffffff) | ((u8)(unsigned)alpha << 24);
            } else {
                flash->color &= 0xffffff;
            }
        }
        if ((float)self->state >= (float)DAT_002eff90 + DAT_002f0f48 + 20.0f && self->active) {
            if (DAT_002cfc8c->byte8b.st1 == 0) {
                FUN_001b1c44(DAT_0034179c, 3);
                FUN_00222f58(self);
            }
        } else {
            self->state++;
        }
        if (self->state >= DAT_002eff94) {
            FUN_00103628(self, 1);
            self->done = 1;
            self->state = -1;
        }
    }
    if (!self->has_choice && self->panes[1])
        ((PrizeText *)self->panes[1])->Hide(!IsShown(self));
    FUN_00103128(self);
    FUN_00221f84(DAT_0034a268);
    FUN_002223fc(DAT_0034a26c);
}
