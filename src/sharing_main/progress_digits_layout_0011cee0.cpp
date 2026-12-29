/* HSTMATCH module=hstp_trans_main.prx start=0x0011cee0 end=0x0011d3d0 symbol=FUN_0011cee0 lang=c++ */
/* Reconstruction by an AI agent: port of number_row_layout_00112ed8.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the number is clamped by an inline function that takes its limits by reference; exact match verified; names and types await human review. */
/* Shows a whole number with one row of the digit sprites of a progress bar, left to right from the first sprite, each digit with its own trim at the right and at the bottom. */
#define HST_SPRITE_ASSERT
#include "hst/number_pane.h"

#pragma inline_depth(8)

#define ROUND_UP 0.001f
#define MOST_ROWS 15

struct ProgressDigits {
    NumberPane *pane;
    int first;                          /* 0x04 sprite */
    int count;                          /* 0x08 digits of a row */
    int unk0c;
    int zero_frame[MOST_ROWS];          /* 0x10 picture of the digit 0 */
    bool hide_zeros[MOST_ROWS]; /* 0x4c leading zeros are not drawn */
    signed char trim_right[MOST_ROWS];  /* 0x5b */
    signed char trim_bottom[MOST_ROWS]; /* 0x6a */

};

extern "C" {
extern int DAT_002d152c[];              /* powers of ten */
extern int DAT_003801ac;          /* lowest number */
float fabsf(float);
float FUN_0000bd44(float);
void FUN_00105470(NumberDigit *, bool);
void FUN_001055d8(NumberDigit *);
}

static inline int DigitAt(const int &v, int k)
{
    return (v % DAT_002d152c[k]) / DAT_002d152c[k - 1];
}

/* Largest number with so many digits. */
static inline int Highest(int digits)
{
    return digits >= 9 ? 999999999 : DAT_002d152c[digits] - 1;
}

static inline void SetFrame(NumberDigit *digit, int frame)
{
    digit->frame = frame;
    digit->last_frame = frame;
}

/* The limits are references: the lowest number is read again where it is used. */
static inline int Clamp(const int & v, const int & lo, const int & hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" void FUN_0011cee0(ProgressDigits *self, float number, int row)
{
    int n = (int)FUN_0000bd44(ROUND_UP + fabsf(number));
    int count = self->count;
    int first = self->first + row * count;
    NumberPane *pane = self->pane;
    pane->Check(first);
    NumberDigit **items = pane->items;
    short x = items[(unsigned)first]->x0;
    pane->Check(first);
    short y = items[(unsigned)first]->y0;
    int whole = Clamp(n, DAT_003801ac, Highest(count));
    bool leading = self->hide_zeros[row];
    for (int i = 0; i < count; i++) {
        if (i == count - 1)
            leading = false;
        int digit = DigitAt(whole, count - i);
        FUN_00105470(self->pane->GetSprite(first + i), digit == 0 && leading);
        SetFrame(self->pane->GetSprite(first + i), self->zero_frame[row] + digit);
        FUN_001055d8(self->pane->GetSprite(first + i));
        self->pane->GetSprite(first + i)->ShiftX(x);
        self->pane->GetSprite(first + i)->MoveY(y);
        self->pane->GetSprite(first + i)->x1 += self->trim_right[row];
        self->pane->GetSprite(first + i)->y1 += self->trim_bottom[row];
        pane = self->pane;
        pane->Check(first + i);
        items = pane->items;
        x = items[(unsigned)(first + i)]->x1;
        if (digit != 0)
            leading = false;
    }
}
