/* HSTMATCH module=hstp_trans_main.prx start=0x001e6600 end=0x001e6dd4 symbol=FUN_001e6600 lang=c++ rodata=0x002d6f2c helpers=FUN_001df9b4@0x001df9b4-0x001df9e0 */
/* Reconstruction by an AI agent: port of wheel_gather_001d8854.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. Matching idiom: the inline helpers Mean and Distance put their result in a parameter, which fixes the order of the loads. */
#include "hst/wheel_slots.h"

extern "C" {
extern const char DAT_002d72b4[];   /* "ERROR: MainMenu::Resource::ChangeState():%d: unknown state.\n" */
extern int DAT_003f343c;
extern int DAT_003f3458;
extern int DAT_003f398c;
extern float DAT_00392ac4;
float sqrtf(float);
void FUN_00105470(Rect *, bool);
void FUN_001e6dd4(Wheel *);
void FUN_001df9e0(Wheel *);
void FUN_001df9f4(WheelPanel *);
void FUN_001dfde4(Wheel *);
void FUN_001dfe8c(Wheel *);
bool FUN_001dff1c(int, int);
void FUN_001dff28(WheelPanel *);
void FUN_001dff3c(Wheel *);
void FUN_001e35f4(Wheel *, int, int);
void FUN_001e3fe8(Rect *);
void FUN_001e4054(WheelCell *, unsigned *);
int FUN_001e7d7c(int);
void FUN_00241314(int);
void FUN_0027ce90(WheelWindows *);
void FUN_0029140c(WheelArrow *);
void FUN_002b0e70(int, int);
static void FUN_001df9b4(...) {}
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
        FUN_001dff3c(self);
        FUN_001dff28(self->panel);
        for (unsigned i = 0; i < 4; i++)
            FUN_001e3fe8(self->arrow[i]);
        FUN_001e3fe8(self->next);
        FUN_001e3fe8(self->front);
        FUN_001e4054(&self->cell, 0);
        self->unk178 = 1.86f;
        self->shade->color &= 0xffffff;
        break;
    case 1:
        self->frames = 6.0f;
        if (!FUN_001dff1c(self->nextCur, self->cur))
            FUN_001dfe8c(self);
        self->nextCur = self->cur - 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal - 1.0f;
        if (self->goal > 6.0f) {
            self->goal -= 6.0f;
            self->offset -= 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->arrowCell[0]);
        FUN_0029140c(&self->arrowCell[2]);
        break;
    case 2:
        self->frames = 6.0f;
        if (!FUN_001dff1c(self->nextCur, self->cur))
            FUN_001dfe8c(self);
        self->nextCur = self->cur + 1;
        self->goal = 6.0f - (float)self->nextCur;
        self->offset = self->goal + 1.0f;
        if (self->goal < 0.0f) {
            self->goal += 6.0f;
            self->offset += 6.0f;
        }
        FUN_001dfde4(self);
        FUN_0029140c(&self->arrowCell[1]);
        FUN_0029140c(&self->arrowCell[3]);
        break;
    case 3:
    case 4:
        break;
    case 5:
        DAT_003f343c = self->cur;
        if (self->menu == 1) {
            self->dialog.Open();
            FUN_001df9f4(self->panel);
        } else if (self->menu == 2) {
            FUN_0027ce90(&self->windows);
            FUN_001df9f4(self->panel);
        } else if (self->menu == 3) {
            FUN_00241314(DAT_003f398c);
            FUN_001df9f4(self->panel);
        } else {
            FUN_001df9e0(self);
            switch (self->cur) {
            case 0:
            case 1:
                FUN_002b0e70(FUN_001e7d7c(DAT_003f3458), 24);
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
        FUN_001df9e0(self);
        break;
    case 7:
        FUN_001e35f4(self, 5, 0);
        break;
    default:
        FUN_001df9b4(DAT_002d72b4, self->state);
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
extern "C" void FUN_001e6600(Wheel *self, Rect **slots)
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
        SetAlpha(slots[i], Min(dist / 192.0f, DAT_00392ac4));
        if (dist < 20.0f) {
            CenterAt(slots[i], self->centerX, self->centerY);
            FUN_00105470(slots[i], true);
        }
    }
    FUN_00105470(self->next, true);
    FUN_00105470(self->front, true);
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
                    FUN_001e35f4(self, 5, 0);
                    break;
                case 1:
                    self->menu = 2;
                    FUN_001e35f4(self, 5, 0);
                    break;
                case 2:
                    FUN_001e35f4(self, 5, 0);
                    break;
                case 3:
                    FUN_001e35f4(self, 7, 0);
                    break;
                case 4:
                    FUN_001e35f4(self, 5, 0);
                    break;
                case 5:
                    self->menu = 3;
                    FUN_001e35f4(self, 5, 0);
                    break;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            if (!entering)
                FUN_001e6dd4(self);
            break;
        }
    }
}
