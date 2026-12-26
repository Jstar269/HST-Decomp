/* HSTMATCH module=hstp_trans_main.prx start=0x0011d838 end=0x0011e248 symbol=FUN_0011d838 lang=c++ */
/* Hand-written reconstruction: port of progress_bar_update_001135c0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: volatile on the two limits, so that they are read again. */
/* One frame of a progress bar: eases the value towards its goal, stretches the bar (left end, middle, right end), shows the per cent number and puts the sign behind it. */
#include "hst/number_pane.h"

#define EASE 0.16f
#define ROUND_UP 0.0005f
#define EMPTY 0.001f
#define END_MARGIN 16
#define FRAME_MARGIN 8

/* Sprites of a bar, counted from its first one. */
enum { BAR_FRAME = 0, BAR_LEFT = 3, BAR_MIDDLE = 4, BAR_RIGHT = 5, BAR_NUMBER = 8, BAR_SIGN = 9 };

extern "C" {
void FUN_00110f4c(const char *, ...);
extern const char DAT_002d1384[];       /* "assertion ..." */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* file name */
}
#define HST_ASSERT(cond, line) \
    do { if (!(cond)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, line); for (;;) {} } } while (0)

struct ProgressDigits;

struct BarHost {
    NumberPane *pane;
};

struct ProgressBar {
    BarHost *host;
    ProgressDigits *digits;
    int unk08;
    int first;                  /* 0x0c */
    int width;                  /* 0x10 */
    float value;                /* 0x14 */
    float goal;                 /* 0x18 */
    float low, high;            /* 0x1c */
};

extern "C" {
extern volatile float DAT_003801b4, DAT_003801b8;       /* limits of the filled part */
void FUN_00105470(NumberDigit *, int);
void FUN_0011cee0(ProgressDigits *, float, int);
}

static inline float Limit(float v, const volatile float &lo, const volatile float &hi)
{
    float r = lo;
    if (v < lo)
        return r;
    r = hi;
    if (v > hi)
        return r;
    return v;
}

static inline NumberDigit *GetSprite(NumberPane *pane, int sprite_index)
{
    HST_ASSERT(sprite_index >= 0 && sprite_index < pane->count, 1014);
    return pane->Item(sprite_index);
}

extern "C" void FUN_0011d838(ProgressBar *self)
{
    int first = self->first;
    if (GetSprite(self->host->pane, first)->flags & 3)
        return;
    self->value += EASE * (self->goal - self->value);
    float filled = 0.0f;
    float range = self->high - self->low;
    if (range > 0.0f)
        filled = Limit(ROUND_UP + self->value / range, DAT_003801b4, DAT_003801b8);
    int fill = (int)((float)self->width * filled);
    int width = self->host->pane->Item(first + BAR_LEFT)->Width() + self->host->pane->Item(first + BAR_RIGHT)->Width();
    fill -= END_MARGIN;
    width = fill < width ? width : fill;
    if (filled < EMPTY) {
        FUN_00105470(GetSprite(self->host->pane, first + BAR_LEFT), true);
        FUN_00105470(GetSprite(self->host->pane, first + BAR_MIDDLE), true);
        FUN_00105470(GetSprite(self->host->pane, first + BAR_RIGHT), true);
    } else {
        FUN_00105470(GetSprite(self->host->pane, first + BAR_LEFT), false);
        FUN_00105470(GetSprite(self->host->pane, first + BAR_MIDDLE), false);
        FUN_00105470(GetSprite(self->host->pane, first + BAR_RIGHT), false);
        GetSprite(self->host->pane, first + BAR_LEFT)->MoveTo(GetSprite(self->host->pane, first)->x0 + FRAME_MARGIN, GetSprite(self->host->pane, first)->y0 + FRAME_MARGIN);
        GetSprite(self->host->pane, first + BAR_RIGHT)->MoveTo(width + GetSprite(self->host->pane, first + BAR_LEFT)->x0 - self->host->pane->Item(first + BAR_RIGHT)->Width(),
                                                GetSprite(self->host->pane, first + BAR_LEFT)->y0);
        GetSprite(self->host->pane, first + BAR_MIDDLE)->x0 = GetSprite(self->host->pane, first + BAR_LEFT)->x1;
        GetSprite(self->host->pane, first + BAR_MIDDLE)->y0 = GetSprite(self->host->pane, first + BAR_LEFT)->y0;
        GetSprite(self->host->pane, first + BAR_MIDDLE)->x1 = GetSprite(self->host->pane, first + BAR_RIGHT)->x0;
        GetSprite(self->host->pane, first + BAR_MIDDLE)->y1 = GetSprite(self->host->pane, first + BAR_RIGHT)->y1;
    }
    FUN_0011cee0(self->digits, 100.0f * filled, 0);
    NumberDigit *number = GetSprite(self->host->pane, first + BAR_NUMBER);
    NumberDigit *sign = GetSprite(self->host->pane, first + BAR_SIGN);
    sign->MoveTo(number->x1, number->y0 + (number->Height() - sign->Height()) / 2);
    GetSprite(self->host->pane, first + BAR_SIGN)->ShiftX(4);
}
