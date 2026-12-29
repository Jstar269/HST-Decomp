/* HSTMATCH module=EBOOT.BIN start=0x0010f9d8 end=0x0011020c symbol=FUN_0010f9d8 lang=c++ data=0x002d9248 helpers=FUN_000dff70@0x000dff70-0x000e00a4 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the limits are references instead of volatile; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the real function FUN_000dff70 in front, placed by helpers=, for the compiler state that a function with double arithmetic leaves behind (it swaps two instructions of the prologue). The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Shows a number with one decimal place on a number pane, or a row of dashes for a negative one: picks the picture of each digit, then lays the drawn ones out in a row with the asked alignment. */
#include "hst/number_pane.h"
#include "hst/decay_value.h"

#define FRAME_PLUS 11
#define FRAME_MINUS 12

extern "C" {
extern int DAT_002c114c[];              /* powers of ten */
extern int DAT_002d923c, DAT_002d9240; /* limits of the first decimal */
extern int DAT_002d9244;       /* lowest whole part */
float fabsf(float);
int FUN_000143b0(char *, const char *, ...);
int FUN_0000d62c(const char *);
void FUN_000ffb3c(NumberDigit *, bool);
void FUN_000ffca4(NumberDigit *);
}

static inline int DigitAt(const int &v, int k)
{
    return (v % DAT_002c114c[k]) / DAT_002c114c[k - 1];
}

/* The limits are references: the lowest value is read again where it is used. */
static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

static inline void Advance(NumberPane *self, int i, int &x)
{
    FUN_000ffca4(self->Item(i));
    x += self->gap + self->Item(i)->Width();
}

/* Largest number with so many digits. */
static inline int Highest(int digits) { return DAT_002c114c[digits] - 1; }

static inline void SetFrame(NumberDigit *digit, int frame)
{
    digit->frame = frame;
    digit->last_frame = frame;
}

static inline void PutSign(NumberPane *self, int i, int frame)
{
    SetFrame(self->Item(i), self->zero_frame + frame);
    FUN_000ffb3c(self->Item(i), false);
}

extern "C" void FUN_000dff70(DecayValue *self)
{
    DecayStep(self);
}

extern "C" void FUN_0010f9d8(NumberPane *self, float number, bool sign)
{
    int first = -1;
    int drawn = 0;
    int x = self->gap / 2;
    bool negative = number < 0.0f;
    char text[64];
    FUN_000143b0(text, "%12.2f", fabsf(number));
    int tenths = Clamp(text[10] - '0', DAT_002d923c, DAT_002d9240);
    int n = FUN_0000d62c(text);
    int count = self->count;
    int whole = Clamp(n, DAT_002d9244, Highest(count - 2));
    if (negative) {
        if (!sign) {
            for (int i = 0; i < count; i++) {
                FUN_000ffb3c(self->Item(i), i < count - 4);
                if (i == count - 2)
                    SetFrame(self->Item(i), self->point_frame);
                else
                    SetFrame(self->Item(i), self->dash_frame);
                if (!(self->Item(i)->flags & 3)) {
                    if (first < 0)
                        first = i;
                    drawn++;
                    Advance(self, i, x);
                }
            }
        } else {
            unsigned char leading = self->hide_zeros;
            for (int i = 0; i < count; i++) {
                if (i == count - 3)
                    leading = false;
                if (i == count - 2) {
                    FUN_000ffb3c(self->Item(i), false);
                    SetFrame(self->Item(i), self->point_frame);
                } else if (i == count - 1) {
                    FUN_000ffb3c(self->Item(i), false);
                    SetFrame(self->Item(i), self->zero_frame + tenths);
                } else {
                    int digit = DigitAt(whole, count - i - 2);
                    FUN_000ffb3c(self->Item(i), digit == 0 && leading);
                    SetFrame(self->Item(i), self->zero_frame + digit);
                    if (digit != 0) {
                        leading = false;
                        if (negative && i - 1 >= 0) {
                            PutSign(self, i - 1, FRAME_MINUS);
                            first = i - 1;
                            drawn++;
                            Advance(self, i, x);
                        }
                    }
                }
                if (!(self->Item(i)->flags & 3)) {
                    if (first < 0)
                        first = i;
                    drawn++;
                    Advance(self, i, x);
                }
            }
        }
    } else {
        unsigned char leading = self->hide_zeros;
        for (int i = 0; i < count; i++) {
            if (i == count - 3)
                leading = false;
            if (i == count - 2) {
                FUN_000ffb3c(self->Item(i), false);
                SetFrame(self->Item(i), self->point_frame);
            } else if (i == count - 1) {
                FUN_000ffb3c(self->Item(i), false);
                SetFrame(self->Item(i), self->zero_frame + tenths);
            } else {
                int digit = DigitAt(whole, count - i - 2);
                FUN_000ffb3c(self->Item(i), digit == 0 && leading);
                SetFrame(self->Item(i), self->zero_frame + digit);
                if (digit != 0) {
                    leading = false;
                    if (sign && i - 1 >= 0) {
                        PutSign(self, i - 1, FRAME_PLUS);
                        first = i - 1;
                        drawn++;
                        Advance(self, i, x);
                    }
                }
            }
            if (!(self->Item(i)->flags & 3)) {
                if (first < 0)
                    first = i;
                drawn++;
                Advance(self, i, x);
            }
        }
    }
    x += self->gap / 2;
    switch (self->align) {
    case 0:
        x = self->pane_width - x;
        break;
    case 1:
        x = (self->pane_width - x) / 2;
        break;
    case 2:
        x = 0;
        break;
    }
    short left = x + self->Item(0)->x0 + self->gap / 2;
    short top = self->Item(0)->y0;
    for (int j = first; j < first + drawn; j++) {
        self->Item(j)->ShiftX(left);
        self->Item(j)->MoveY(top);
        short width = self->Item(j)->frame == self->point_frame ? self->Item(j)->Width() : self->width;
        self->Item(j)->x1 = width + self->Item(j)->x0;
        self->Item(j)->y1 = self->height + self->Item(j)->y0;
        left = self->gap + self->Item(j)->x1;
    }
}
