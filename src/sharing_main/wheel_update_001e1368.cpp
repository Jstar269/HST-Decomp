/* HSTMATCH module=hstp_trans_main.prx start=0x001e1368 end=0x001e1e5c symbol=FUN_001e1368 lang=c++ */
/* Reconstruction by an AI agent: port of wheel_update_001d3564.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/wheel_update_001d3564.cpp. */
#include "hst/wheel_slots.h"

extern "C" {
extern const int DAT_002d6a04[4][6];    /* pictures of the slots, by menu */
extern float DAT_00392ac0;
extern float DAT_00392ac4;
extern char *DAT_003ea8e8;
float sqrtf(float);
void FUN_00105470(Rect *, bool);
void FUN_001054c0(Rect *, int);
void FUN_001055d8(Rect *);
void FUN_0011fc80(Rect *);
Vec4 *FUN_00057f98(Vec4 *);
void FUN_001de728(Wheel *, int);
void FUN_001e1e5c(Rect *, const Rect *);
void FUN_001e1e80(Rect *, int);
void FUN_001e1e8c(Rect *, float, float);
int FUN_001e1f70(float, int, int);
int FUN_001e1fa4(const int *, const float *);
float FUN_001e1fcc(Wheel *, Vec4 *, int);
float FUN_001e20f4(const float *, const float *);
void FUN_001e2114(Rect *, short, short);
unsigned char FUN_001e21a8(const Rect *);
void FUN_001e35f4(Wheel *, int, int);
void FUN_001e3fe8(Rect *);
short FUN_001e400c(const Rect *);
short FUN_001e4030(const Rect *);
int FUN_0027ff44(void);
int FUN_00280524(void *);
void FUN_002910e4(Sub *, unsigned *, int);
int FUN_002b0bec(WheelGuide *);
int FUN_002b0c34(WheelGuide *);
}

static inline float Min(const float &a, const float &b) { return FUN_001e20f4(&a, &b); }
static inline int Least(const int &a, const float &b) { return FUN_001e1fa4(&a, &b); }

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
        int n = DAT_002d6a04[self->menu][(self->cur + i) % self->count];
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
extern "C" void FUN_001e1368(Wheel *self)
{
    int busy = (unsigned char)FUN_002b0bec(&self->guide);
    FUN_00105470(self->cursor, 1);
    switch (self->state) {
    case 3: {
        bool done = true;
        for (int i = 0; i < self->count; i++) {
            if (FUN_001e21a8(self->rects[i]))
                continue;
            done = false;
            if (self->entering && i == 0)
                continue;
            short x = FUN_001e4030(self->rects[i]);
            short y = FUN_001e400c(self->rects[i]);
            FUN_001e2114(self->rects[i], (short)(int)((float)x + 0.26f * (float)(self->centerX - x)),
                         (short)(int)((float)y + 0.26f * (float)(self->centerY - y)));
            int dx = (self->centerX - FUN_001e4030(self->rects[i])) * (self->centerX - FUN_001e4030(self->rects[i]));
            int dy = (self->centerY - FUN_001e400c(self->rects[i])) * (self->centerY - FUN_001e400c(self->rects[i]));
            float dist = sqrtf((float)(dx + dy));
            SetAlpha(self->rects[i], Min(dist / 192.0f, DAT_00392ac4));
            if (dist < 20.0f) {
                FUN_001e2114(self->rects[i], self->centerX, self->centerY);
                FUN_001e3fe8(self->rects[i]);
            }
        }
        FUN_001e3fe8(self->next);
        FUN_001e3fe8(self->front);
        if (done || self->frame >= 16) {
            for (int i = 1; i < self->count; i++)
                self->rects[i]->color = 0x80808080;
            FUN_001e35f4(self, 4, 0);
            FUN_001de728(self, self->entering);
        }
        SetPictures(self);
        break;
    }
    case 4:
        if (!busy || FUN_002b0c34(&self->guide)) {
            bool done = true;
            for (int i = 0; i < self->count; i++) {
                FUN_0011fc80(self->rects[i]);
                Vec4 pos;
                FUN_00057f98(&pos);
                FUN_001e1fcc(self, &pos, i);
                short x = FUN_001e4030(self->rects[i]);
                short y = FUN_001e400c(self->rects[i]);
                FUN_001e2114(self->rects[i], (short)(int)((float)x + 0.38f * (pos.x - (float)x)),
                             (short)(int)((float)y + 0.38f * (pos.y - (float)y)));
                float dx = (pos.x - (float)FUN_001e4030(self->rects[i])) * (pos.x - (float)FUN_001e4030(self->rects[i]));
                float dy = (pos.y - (float)FUN_001e400c(self->rects[i])) * (pos.y - (float)FUN_001e400c(self->rects[i]));
                float dist = sqrtf(dx + dy);
                SetAlpha2(self->rects[i], 1.0f - Min(dist / 48.0f, DAT_00392ac0));
                if (dist < 20.0f)
                    FUN_001e2114(self->rects[i], pos.x, pos.y);
                else
                    done = false;
            }
            FUN_001e3fe8(self->next);
            FUN_001e3fe8(self->front);
            if (done) {
                for (int i = 1; i < self->count; i++)
                    self->rects[i]->color = 0x80808080;
                FUN_001e35f4(self, 0, 0);
            }
            SetPictures(self);
        }
        break;
    default: {
        for (int i = 0; i < self->count; i++) {
            int n = DAT_002d6a04[self->menu][(self->cur + i) % self->count];
            if (i == 0)
                self->rects[i]->SetIndex(self->first + n);
            else
                self->rects[i]->SetIndex(self->base + n);
            FUN_001055d8(self->rects[i]);
        }
        int edge = self->count - 1;
        for (int i = 0; i < self->count; i++) {
            if (self->state == 1 || self->state == 2) {
                float t = (float)Least(self->frame + 1, self->frames) / self->frames;
                if (i == 0 || (i == 1 && self->state == 2) || (i == edge && self->state == 1)) {
                    float u = i == 0 ? t : 1.0f - t;
                    short w = FUN_001e1f70(u, self->near.w, self->far.w);
                    short h = FUN_001e1f70(u, self->near.h, self->far.h);
                    self->rects[i]->x1 = w + self->rects[i]->x0;
                    self->rects[i]->y1 = h + self->rects[i]->y0;
                    self->rects[i]->color = (((int)(128.0f * (1.0f - t)) & 0xff) << 24) | 0x808080;
                }
            }
            Vec4 pos;
            FUN_00057f98(&pos);
            float scale = FUN_001e1fcc(self, &pos, i);
            FUN_001e1e8c(self->rects[i], scale, scale);
            FUN_001e2114(self->rects[i], pos.x, pos.y);
        }
        if (self->state == 1 || self->state == 2) {
            FUN_0011fc80(self->next);
            FUN_001e1e80(self->next, self->first + (self->count + (self->cur + (self->state == 2 ? 1 : -1))) % self->count);
            FUN_001055d8(self->next);
            edge = self->state == 2 ? 1 : edge;
            FUN_001e1e5c(self->next, self->rects[edge]);
            FUN_0011fc80(self->front);
            FUN_001e1e80(self->front, self->base + self->cur);
            FUN_001055d8(self->front);
            FUN_001e1e5c(self->front, self->rects[0]);
        }
        if (self->state == 0) {
            self->cursor->CopyBox(self->rects[0]);
            self->cell.Step(self->cursor, 1);
            FUN_00105470(self->cursor, 0);
        }
        break;
    }
    }
    bool closed = !(unsigned char)FUN_0027ff44();
    bool hide = true;
    int spinning = (unsigned)self->state < 3;
    if (!closed && !Off(spinning))
        hide = false;
    FUN_00105470(self->w1, hide);
    int shop = (self->count + 3 - self->cur) % self->count;
    Rect **slot = &At(self->rects, shop);
    Rect *r = *slot;
    FUN_001e2114(self->w1, FUN_001e4030(r), (short)(r->y0 + 3));
    FUN_002910e4(&self->sub, &self->w1->color, 1);
    bool fresh = false;
    if (closed && FUN_00280524(DAT_003ea8e8 + 0x80))
        fresh = true;
    bool shown = IsShown(self->state);
    FUN_00105470(self->w2, !(fresh && shown) || shop != 0);
    FUN_001e2114(self->w2, FUN_001e4030(*slot), 30.0f + FUN_001e400c(*slot));
    self->panel->SetIdle(busy);
    FUN_001054c0(self->caption, busy);
    FUN_001054c0(self->next, busy);
    FUN_001054c0(self->front, busy);
}
