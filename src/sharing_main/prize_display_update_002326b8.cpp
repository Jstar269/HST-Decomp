/* HSTMATCH module=hstp_trans_main.prx start=0x002326b8 end=0x00232cb4 symbol=FUN_002326b8 lang=c++ */
/* Reconstruction by an AI agent: port of prize_display_update_00223144.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern PadState *DAT_003751d4;
extern int DAT_0039835c;
extern int DAT_00398360;
extern float DAT_00399310;              /* 0.2f */
extern float DAT_00399314;              /* 20.0f */
extern int DAT_003993cc;
extern int DAT_003993d0;
extern char DAT_003eaad8[];
extern PrizeSprites *DAT_003f3598;
extern PrizeSprites *DAT_003f359c;
extern float DAT_003f35b0;
float FUN_000f3560(float, float, float, float);
void FUN_00105470(void *, int);
void FUN_00108a2c(PrizeDisplay *);
void FUN_00108dac(PrizeDisplay *);
void FUN_00108f54(PrizeDisplay *, int);
void FUN_001bfc3c(void *, int);
int FUN_001c0010(void *, int);
void FUN_00231034(PrizeSprites *, int);
void FUN_002314f8(PrizeSprites *);
void FUN_002316a8(PrizeSprites *, int);
void FUN_00231970(PrizeSprites *);
void FUN_002324cc(PrizeDisplay *);
void FUN_0023576c(PrizeArea *, const int *, const int *, const int *, const int *);
}

static inline void SetArea(PrizeSprites *sprites, int x0, int y0, int x1, int y1)
{
    int w = x1 - x0;
    int h = y1 - y0;
    FUN_0023576c(&sprites->area, &x0, &y0, &w, &h);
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
    if (self->state >= 0 && (float)self->state >= (float)DAT_0039835c + DAT_00399314 + 20.0f)
        ok = 1;
    if (ok != 0 && self->active != 0)
        res = 1;
    return res;
}

/* One frame of the prize display. */
extern "C" void FUN_002326b8(PrizeDisplay *self)
{
    if (self->unk64 >= 0 && !FUN_001c0010(DAT_003eaad8, self->unk64))
        self->unk64 = -1;
    if (self->state >= 0) {
        float scale = self->panes[0]->scale;
        if (self->state < 100)
            scale = FUN_000f3560(scale, 1.0f, DAT_00399310, 0.01f);
        else
            scale = FUN_000f3560(scale, DAT_003f35b0, DAT_00399310, 0.01f);
        for (int i = 0; i < PRIZE_PANE_COUNT; i++) {
            if (self->panes[i])
                self->panes[i]->scale = scale;
        }
        FUN_00108dac(self);
        if ((float)self->state == (float)DAT_0039835c + DAT_00399314) {
            PrizeFrame *f = self->area1;
            SetArea(DAT_003f3598, Shift(f->x0, self->base_x), Shift(f->y0, self->base_y), Shift(f->x1, self->base_x),
                    Shift(f->y1, self->base_y));
            ClearRows(DAT_003f3598);
            FUN_00231034(DAT_003f3598, DAT_003993cc);
            if (self->alt_layout) {
                PrizeFrame *g = self->area2;
                SetArea(DAT_003f359c, Shift(g->x0, self->base_x), Shift(g->y0, self->base_y), Shift(g->x1, self->base_x),
                    Shift(g->y1, self->base_y));
                ClearRows(DAT_003f359c);
                FUN_002316a8(DAT_003f359c, DAT_003993d0);
            }
            FUN_00105470(self->flash, 0);
            self->flash->color = 0xffffffff;
        }
        if ((float)self->state >= (float)DAT_0039835c + DAT_00399314) {
            float t = (float)self->state - ((float)DAT_0039835c + DAT_00399314);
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
        if ((float)self->state >= (float)DAT_0039835c + DAT_00399314 + 20.0f && self->active) {
            if (DAT_003751d4->byte8b.st1 == 0) {
                FUN_001bfc3c(DAT_003eaad8, 3);
                FUN_002324cc(self);
            }
        } else {
            self->state++;
        }
        if (self->state >= DAT_00398360) {
            FUN_00108f54(self, 1);
            self->done = 1;
            self->state = -1;
        }
    }
    if (!self->has_choice && self->panes[1])
        ((PrizeText *)self->panes[1])->Hide(!IsShown(self));
    FUN_00108a2c(self);
    FUN_002314f8(DAT_003f3598);
    FUN_00231970(DAT_003f359c);
}
