/* HSTMATCH module=EBOOT.BIN start=0x001135c0 end=0x00113a70 symbol=FUN_001135c0 lang=c++ */
/* Hand-written reconstruction from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: volatile on the two limits, so that they are read again. */
/* One frame of a progress bar: eases the value towards its goal, stretches the bar (left end, middle, right end), shows the per cent number and puts the sign behind it. */
#include "hst/number_pane.h"

#define EASE 0.16f
#define ROUND_UP 0.0005f
#define EMPTY 0.001f
#define END_MARGIN 16
#define FRAME_MARGIN 8

/* Sprites of a bar, counted from its first one. */
enum { BAR_FRAME = 0, BAR_LEFT = 3, BAR_MIDDLE = 4, BAR_RIGHT = 5, BAR_NUMBER = 8, BAR_SIGN = 9 };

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

    NumberDigit *&Sprite(unsigned i) { return host->pane->items[i]; }
};

extern "C" {
extern volatile float DAT_002d9368, DAT_002d936c;       /* limits of the filled part */
void FUN_000ffb3c(NumberDigit *, int);
void FUN_00112ed8(ProgressDigits *, float, int);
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

extern "C" void FUN_001135c0(ProgressBar *self)
{
    int first = self->first;
    if (self->Sprite(first)->flags & 3)
        return;
    self->value += EASE * (self->goal - self->value);
    float filled = 0.0f;
    float range = self->high - self->low;
    if (range > 0.0f)
        filled = Limit(ROUND_UP + self->value / range, DAT_002d9368, DAT_002d936c);
    int fill = (int)((float)self->width * filled);
    int width = self->Sprite(first + BAR_LEFT)->Width() + self->Sprite(first + BAR_RIGHT)->Width();
    fill -= END_MARGIN;
    width = fill < width ? width : fill;
    if (filled < EMPTY) {
        FUN_000ffb3c(self->Sprite(first + BAR_LEFT), true);
        FUN_000ffb3c(self->Sprite(first + BAR_MIDDLE), true);
        FUN_000ffb3c(self->Sprite(first + BAR_RIGHT), true);
    } else {
        FUN_000ffb3c(self->Sprite(first + BAR_LEFT), false);
        FUN_000ffb3c(self->Sprite(first + BAR_MIDDLE), false);
        FUN_000ffb3c(self->Sprite(first + BAR_RIGHT), false);
        self->Sprite(first + BAR_LEFT)->MoveTo(self->Sprite(first)->x0 + FRAME_MARGIN, self->Sprite(first)->y0 + FRAME_MARGIN);
        self->Sprite(first + BAR_RIGHT)->MoveTo(width + self->Sprite(first + BAR_LEFT)->x0 - self->Sprite(first + BAR_RIGHT)->Width(),
                                                self->Sprite(first + BAR_LEFT)->y0);
        self->Sprite(first + BAR_MIDDLE)->x0 = self->Sprite(first + BAR_LEFT)->x1;
        self->Sprite(first + BAR_MIDDLE)->y0 = self->Sprite(first + BAR_LEFT)->y0;
        self->Sprite(first + BAR_MIDDLE)->x1 = self->Sprite(first + BAR_RIGHT)->x0;
        self->Sprite(first + BAR_MIDDLE)->y1 = self->Sprite(first + BAR_RIGHT)->y1;
    }
    FUN_00112ed8(self->digits, 100.0f * filled, 0);
    NumberDigit *number = self->Sprite(first + BAR_NUMBER);
    NumberDigit *sign = self->Sprite(first + BAR_SIGN);
    sign->MoveTo(number->x1, number->y0 + (number->Height() - sign->Height()) / 2);
    self->Sprite(first + BAR_SIGN)->ShiftX(4);
}
