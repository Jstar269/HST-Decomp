/* HSTMATCH module=EBOOT.BIN start=0x001d8854 end=0x001d9028 symbol=FUN_001d8854 lang=c++ rodata=0x002c69e4 helpers=FUN_001d08f0@0x001d08f0-0x001d091c */
/* Reconstruction by an AI agent from the disassembly (state change from wheel_menu_input_001d2138.cpp, layout from hst/wheel_slots.h); exact match verified; names and types await human review. Matching idiom: the inline helpers Mean and Distance put their result in a parameter, which fixes the order of the loads. */
#include "hst/wheel_slots.h"

extern "C" {
extern const char DAT_002c6ed0[];   /* "ERROR: MainMenu::Resource::ChangeState():%d: unknown state.\n" */
extern int DAT_0034a104;
extern int DAT_0034a120;
extern int DAT_0034a65c;
extern float DAT_002eacb0;
float sqrtf(float);
void FUN_000ffb3c(Rect *, bool);
void FUN_001d9028(Wheel *);
void FUN_001d1bdc(Wheel *);
void FUN_001d1bf0(WheelPanel *);
void FUN_001d1fe0(Wheel *);
void FUN_001d2088(Wheel *);
bool FUN_001d2118(int, int);
void FUN_001d2124(WheelPanel *);
void FUN_001d2138(Wheel *);
void FUN_001d57f0(Wheel *, int, int);
void FUN_001d61e4(Rect *);
void FUN_001d6264(WheelCell *, unsigned *);
int FUN_001d9cc4(int);
void FUN_00231214(int);
void FUN_0026beb8(WheelWindows *);
void FUN_0027ff98(WheelArrow *);
void FUN_002a1a64(int, int);
static void FUN_001d08f0(...) {}
}

static inline float Min1(const float *a, const float *b) { if (!(*a > *b)) return *a; return *b; }
static inline float Min(const float &v, const float &hi) { return Min1(&v, &hi); }

static inline void SetAlpha(Rect *r, float a)
{
    r->color = (((int)(255.0f * a) & 0xff) << 24) | (r->color & 0xffffff);
}

/* Records the previous state and runs the entry action of the new one (same as in wheel_menu_input_001d2138.cpp). */
static inline void SetState(Wheel *self, int s)
{
    self->frame = 0;
    self->prevState = self->state;
    self->state = s;
    switch (self->state) {
    case 0:
        FUN_001d2138(self);
        FUN_001d2124(self->panel);
        for (unsigned i = 0; i < 4; i++)
            FUN_001d61e4(self->arrow[i]);
        FUN_001d61e4(self->next);
        FUN_001d61e4(self->front);
        FUN_001d6264(&self->cell, 0);
        self->unk178 = 1.86f;
        self->shade->color &= 0xffffff;
        break;
    case 1:
        self->frames = 6.0f;
        if (!FUN_001d2118(self->nextCur, self->cur))
            FUN_001d2088(self);
        self->nextCur = self->cur - 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal - 1.0f;
        if (self->goal > 6.0f) {
            self->goal -= 6.0f;
            self->offset -= 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->arrowCell[0]);
        FUN_0027ff98(&self->arrowCell[2]);
        break;
    case 2:
        self->frames = 6.0f;
        if (!FUN_001d2118(self->nextCur, self->cur))
            FUN_001d2088(self);
        self->nextCur = self->cur + 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal + 1.0f;
        if (self->goal < 0.0f) {
            self->goal += 6.0f;
            self->offset += 6.0f;
        }
        FUN_001d1fe0(self);
        FUN_0027ff98(&self->arrowCell[1]);
        FUN_0027ff98(&self->arrowCell[3]);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_0034a104 = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            FUN_001d1bf0(self->panel);
        } else if (self->menu == 2) {
            FUN_0026beb8(&self->windows);
            FUN_001d1bf0(self->panel);
        } else if (self->menu == 3) {
            FUN_00231214(DAT_0034a65c);
            FUN_001d1bf0(self->panel);
        } else {
            FUN_001d1bdc(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002a1a64(FUN_001d9cc4(DAT_0034a120), 24);
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            }
        }
        break;
    case 6:
        FUN_001d1bdc(self);
        break;
    case 7:
        FUN_001d57f0(self, 5, 0);
        break;
    default:
        FUN_001d08f0(DAT_002c6ed0, self->state);
        break;
    }
}




/* Middle between two edges; the result goes back through the second parameter. */
static inline short Mean(int a, int b) { b = (a + b) / 2; return b; }
static inline short MiddleX(const Rect *r) { return Mean(r->x0, r->x1); }
static inline short MiddleY(const Rect *r) { return Mean(r->y0, r->y1); }

/* Distance of a point from the middle of the box. */
static inline float Distance(int x, int y, const Rect *r)
{
    y -= MiddleY(r);
    x -= MiddleX(r);
    return sqrtf((float)(x * x + y * y));
}

static inline void MoveX(Rect *r, short x)
{
    short d = x - r->x0;
    r->x0 = x;
    r->x1 += d;
}
static inline void MoveY(Rect *r, short y)
{
    short d = y - r->y0;
    r->y0 = y;
    r->y1 += d;
}
static inline void MoveCenter(Rect *r, short cx, short cy)
{
    MoveX(r, cx - Width(r) / 2);
    MoveY(r, cy - Height(r) / 2);
}

/* Gathers the slots of the wheel in its centre, then opens the menu of the chosen slot or goes back to the first one. */
extern "C" void FUN_001d8854(Wheel *self, Rect **slots)
{
    bool done = true;
    for (int i = 0; i < self->count; i++) {
        if (slots[i]->flags & 3)
            continue;
        done = false;
        if (self->entering && i == 0)
            continue;
        short x = MidX(slots[i]);
        short y = MidY(slots[i]);
        x += 0.26f * (self->centerX - x);
        y += 0.26f * (self->centerY - y);
        MoveCenter(slots[i], x, y);
        float dist = Distance(self->centerX, self->centerY, slots[i]);
        SetAlpha(slots[i], Min(dist / 192.0f, DAT_002eacb0));
        if (dist < 20.0f) {
            CenterAt(slots[i], self->centerX, self->centerY);
            FUN_000ffb3c(slots[i], true);
        }
    }
    FUN_000ffb3c(self->next, true);
    FUN_000ffb3c(self->front, true);
    if (done || self->frame >= 16) {
        for (int i = 1; i < self->count; i++)
            slots[i]->color = 0x80808080;
        SetState(self, 4);
        unsigned char entering = self->entering;
        switch (self->menu) {
        case 0:
            if (entering) {
                switch (self->cur) {
                case 0:
                    self->menu = 1;
                    FUN_001d57f0(self, 5, 0);
                    break;
                case 1:
                    self->menu = 2;
                    FUN_001d57f0(self, 5, 0);
                    break;
                case 2:
                    FUN_001d57f0(self, 5, 0);
                    break;
                case 3:
                    FUN_001d57f0(self, 7, 0);
                    break;
                case 4:
                    FUN_001d57f0(self, 5, 0);
                    break;
                case 5:
                    self->menu = 3;
                    FUN_001d57f0(self, 5, 0);
                    break;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            if (!entering)
                FUN_001d9028(self);
            break;
        }
    }
}
