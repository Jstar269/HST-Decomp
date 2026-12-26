/* HSTMATCH module=EBOOT.BIN start=0x001d3564 end=0x001d4058 symbol=FUN_001d3564 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (layout from hst/wheel_slots.h; the three ways of moving the slots are the ones of wheel_gather_001d8854 and wheel_spread_001d806c); exact match verified; matching idiom: the cast to float in SetAlpha2 keeps the factor behind the value; names and types await human review. */
#include "hst/wheel_slots.h"

extern "C" {
extern const int DAT_002c6498[4][6];    /* pictures of the slots, by menu */
extern float DAT_002eacac;
extern float DAT_002eacb0;
extern char *DAT_003415a8;
float sqrtf(float);
void FUN_000ffb3c(Rect *, bool);
void FUN_000ffb8c(Rect *, int);
void FUN_000ffca4(Rect *);
void FUN_00114fb8(Rect *);
Vec4 *FUN_00057344(Vec4 *);
void FUN_001d0950(Wheel *, int);
void FUN_001d4058(Rect *, const Rect *);
void FUN_001d407c(Rect *, int);
void FUN_001d4088(Rect *, float, float);
int FUN_001d416c(float, int, int);
int FUN_001d41a0(const int *, const float *);
float FUN_001d41c8(Wheel *, Vec4 *, int);
float FUN_001d42f0(const float *, const float *);
void FUN_001d4310(Rect *, short, short);
unsigned char FUN_001d43a4(const Rect *);
void FUN_001d57f0(Wheel *, int, int);
void FUN_001d61e4(Rect *);
short FUN_001d621c(const Rect *);
short FUN_001d6240(const Rect *);
int FUN_0026ef04(void);
int FUN_0026f4e4(void *);
void FUN_0027fc70(Sub *, unsigned *, int);
int FUN_002a17e0(WheelGuide *);
int FUN_002a1828(WheelGuide *);
}

static inline float Min(const float &a, const float &b) { return FUN_001d42f0(&a, &b); }
static inline int Least(const int &a, const float &b) { return FUN_001d41a0(&a, &b); }

static inline void SetAlpha(Rect *r, float a)
{
    r->color = (((int)(255.0f * a) & 0xff) << 24) | (r->color & 0xffffff);
}

/* Same, by way of the parameter. */
static inline void SetAlpha2(Rect *r, float a)
{
    a = 255.0f * (float)a;
    r->color = (((int)a & 0xff) << 24) | (r->color & 0xffffff);
}
static inline Rect *&At(Rect **rects, int i) { return rects[i]; }

/* The first slot shows the big pictures, the others the small ones. */
static inline void SetPictures(Wheel *self)
{
    for (int i = 0; i < self->count; i++) {
        int n = DAT_002c6498[self->menu][(self->cur + i) % self->count];
        if (i == 0)
            self->rects[i]->SetIndex(self->first + n);
        else
            self->rects[i]->SetIndex(self->base + n);
    }
}

static inline bool IsShown(int state) { return state == 0 || state == 3 || state == 5; }

static inline bool Off(int x)
{
    if (!x)
        return true;
    return false;
}

/* One frame of the wheel's slots. */
extern "C" void FUN_001d3564(Wheel *self)
{
    int busy = (unsigned char)FUN_002a17e0(&self->guide);
    FUN_000ffb3c(self->cursor, 1);
    switch (self->state) {
    case 3: {
        bool done = true;
        for (int i = 0; i < self->count; i++) {
            if (FUN_001d43a4(self->rects[i]))
                continue;
            done = false;
            if (self->entering && i == 0)
                continue;
            short x = FUN_001d6240(self->rects[i]);
            short y = FUN_001d621c(self->rects[i]);
            FUN_001d4310(self->rects[i], (short)(int)((float)x + 0.26f * (float)(self->centerX - x)),
                         (short)(int)((float)y + 0.26f * (float)(self->centerY - y)));
            int dx = (self->centerX - FUN_001d6240(self->rects[i])) * (self->centerX - FUN_001d6240(self->rects[i]));
            int dy = (self->centerY - FUN_001d621c(self->rects[i])) * (self->centerY - FUN_001d621c(self->rects[i]));
            float dist = sqrtf((float)(dx + dy));
            SetAlpha(self->rects[i], Min(dist / 192.0f, DAT_002eacb0));
            if (dist < 20.0f) {
                FUN_001d4310(self->rects[i], self->centerX, self->centerY);
                FUN_001d61e4(self->rects[i]);
            }
        }
        FUN_001d61e4(self->next);
        FUN_001d61e4(self->front);
        if (done || self->frame >= 16) {
            for (int i = 1; i < self->count; i++)
                self->rects[i]->color = 0x80808080;
            FUN_001d57f0(self, 4, 0);
            FUN_001d0950(self, self->entering);
        }
        SetPictures(self);
        break;
    }
    case 4:
        if (!busy || FUN_002a1828(&self->guide)) {
            bool done = true;
            for (int i = 0; i < self->count; i++) {
                FUN_00114fb8(self->rects[i]);
                Vec4 pos;
                FUN_00057344(&pos);
                FUN_001d41c8(self, &pos, i);
                short x = FUN_001d6240(self->rects[i]);
                short y = FUN_001d621c(self->rects[i]);
                FUN_001d4310(self->rects[i], (short)(int)((float)x + 0.38f * (pos.x - (float)x)),
                             (short)(int)((float)y + 0.38f * (pos.y - (float)y)));
                float dx = (pos.x - (float)FUN_001d6240(self->rects[i])) * (pos.x - (float)FUN_001d6240(self->rects[i]));
                float dy = (pos.y - (float)FUN_001d621c(self->rects[i])) * (pos.y - (float)FUN_001d621c(self->rects[i]));
                float dist = sqrtf(dx + dy);
                SetAlpha2(self->rects[i], 1.0f - Min(dist / 48.0f, DAT_002eacac));
                if (dist < 20.0f)
                    FUN_001d4310(self->rects[i], pos.x, pos.y);
                else
                    done = false;
            }
            FUN_001d61e4(self->next);
            FUN_001d61e4(self->front);
            if (done) {
                for (int i = 1; i < self->count; i++)
                    self->rects[i]->color = 0x80808080;
                FUN_001d57f0(self, 0, 0);
            }
            SetPictures(self);
        }
        break;
    default: {
        for (int i = 0; i < self->count; i++) {
            int n = DAT_002c6498[self->menu][(self->cur + i) % self->count];
            if (i == 0)
                self->rects[i]->SetIndex(self->first + n);
            else
                self->rects[i]->SetIndex(self->base + n);
            FUN_000ffca4(self->rects[i]);
        }
        int edge = self->count - 1;
        for (int i = 0; i < self->count; i++) {
            if (self->state == 1 || self->state == 2) {
                float t = (float)Least(self->frame + 1, self->frames) / self->frames;
                if (i == 0 || (i == 1 && self->state == 2) || (i == edge && self->state == 1)) {
                    float u = i == 0 ? t : 1.0f - t;
                    short w = FUN_001d416c(u, self->near.w, self->far.w);
                    short h = FUN_001d416c(u, self->near.h, self->far.h);
                    self->rects[i]->x1 = w + self->rects[i]->x0;
                    self->rects[i]->y1 = h + self->rects[i]->y0;
                    self->rects[i]->color = (((int)(128.0f * (1.0f - t)) & 0xff) << 24) | 0x808080;
                }
            }
            Vec4 pos;
            FUN_00057344(&pos);
            float scale = FUN_001d41c8(self, &pos, i);
            FUN_001d4088(self->rects[i], scale, scale);
            FUN_001d4310(self->rects[i], pos.x, pos.y);
        }
        if (self->state == 1 || self->state == 2) {
            FUN_00114fb8(self->next);
            FUN_001d407c(self->next, self->first + (self->count + (self->cur + (self->state == 2 ? 1 : -1))) % self->count);
            FUN_000ffca4(self->next);
            edge = self->state == 2 ? 1 : edge;
            FUN_001d4058(self->next, self->rects[edge]);
            FUN_00114fb8(self->front);
            FUN_001d407c(self->front, self->base + self->cur);
            FUN_000ffca4(self->front);
            FUN_001d4058(self->front, self->rects[0]);
        }
        if (self->state == 0) {
            self->cursor->CopyBox(self->rects[0]);
            self->cell.Step(self->cursor, 1);
            FUN_000ffb3c(self->cursor, 0);
        }
        break;
    }
    }
    bool closed = !(unsigned char)FUN_0026ef04();
    bool hide = true;
    int spinning = (unsigned)self->state < 3;
    if (!closed && !Off(spinning))
        hide = false;
    FUN_000ffb3c(self->w1, hide);
    int shop = (self->count + 3 - self->cur) % self->count;
    Rect **slot = &At(self->rects, shop);
    Rect *r = *slot;
    FUN_001d4310(self->w1, FUN_001d6240(r), (short)(r->y0 + 3));
    FUN_0027fc70(&self->sub, &self->w1->color, 1);
    bool fresh = false;
    if (closed && FUN_0026f4e4(DAT_003415a8 + 0x80))
        fresh = true;
    bool shown = IsShown(self->state);
    FUN_000ffb3c(self->w2, !(fresh && shown) || shop != 0);
    FUN_001d4310(self->w2, FUN_001d6240(*slot), 30.0f + FUN_001d621c(*slot));
    self->panel->SetIdle(busy);
    FUN_000ffb8c(self->caption, busy);
    FUN_000ffb8c(self->next, busy);
    FUN_000ffb8c(self->front, busy);
}
