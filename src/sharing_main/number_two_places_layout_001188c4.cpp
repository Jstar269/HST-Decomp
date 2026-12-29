/* HSTMATCH module=hstp_trans_main.prx start=0x001188c4 end=0x001196d8 symbol=FUN_001188c4 lang=c++ data=0x0038001c helpers=FUN_000e415c@0x000e415c-0x000e4290 */
/* Reconstruction by an AI agent: port of number_two_places_layout_0011020c.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the limits are references instead of volatile; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the real function FUN_000e415c in front, placed by helpers=, for the compiler state that a function with double arithmetic leaves behind (it swaps two instructions of the prologue). The same code comes without it when another file with double arithmetic was compiled earlier in the same compiler run (docs/MWCC-NOTES.md, 2026-12-29). */
/* Shows a number with two decimal places on a number pane: picks the picture of each digit, then lays the drawn ones out in a row with the asked alignment. */
#define HST_SPRITE_ASSERT
#include "hst/number_pane.h"
#include "hst/decay_value.h"

#pragma inline_depth(8)

#define FRAME_PLUS 11
#define FRAME_MINUS 12

extern "C" {
extern int DAT_002d152c[];              /* powers of ten */
extern int DAT_0038006c, DAT_00380070; /* limits of the first decimal */
extern int DAT_00380074, DAT_00380078; /* limits of the second decimal */
extern int DAT_0038007c;       /* lowest whole part */
extern const char DAT_00380024[], DAT_00380080[], DAT_00380060[]; /* "digit_num >= 4" */
float fabsf(float);
int FUN_000143b0(char *, const char *, ...);
int FUN_0000d644(const char *);
void FUN_00105470(NumberDigit *, bool);
void FUN_001055d8(NumberDigit *);
}

static inline int DigitAt(const int &v, int k)
{
    return (v % DAT_002d152c[k]) / DAT_002d152c[k - 1];
}

/* The limits are references: the lowest value is read again where it is used. */
static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }

static inline void Advance(NumberPane *self, int i, int &x)
{
    FUN_001055d8(self->GetSprite(i));
    x += self->gap + self->Item(i)->Width();
}

/* Largest number with so many digits. */
static inline int Highest(int digits) { return DAT_002d152c[digits] - 1; }

static inline void SetFrame(NumberDigit *digit, int frame)
{
    digit->frame = frame;
    digit->last_frame = frame;
}

static inline void PutSign(NumberPane *self, int i, int frame)
{
    SetFrame(self->GetSprite(i), self->zero_frame + frame);
    FUN_00105470(self->GetSprite(i), false);
}

extern "C" void FUN_000e415c(DecayValue *self)
{
    DecayStep(self);
}

extern "C" void FUN_001188c4(NumberPane *self, float number, bool sign)
{
    int first = -1;
    int drawn = 0;
    int x = self->gap / 2;
    bool negative = number < 0.0f;
    if (negative)
        sign = false;
    char text[64];
    FUN_000143b0(text, "%12.2f", fabsf(number));
    int tenths = Clamp(text[10] - '0', DAT_0038006c, DAT_00380070);
    int hundredths = Clamp(text[11] - '0', DAT_00380074, DAT_00380078);
    int n = FUN_0000d644(text);
    int count = self->count;
    HST_ASSERT(DAT_00380024, DAT_00380080, DAT_00380060, count >= 4, 1880);
    int whole = Clamp(n, DAT_0038007c, Highest(count - 3));
    bool leading = self->hide_zeros;
    int i;
    for (i = 0; i < count; i++) {
        if (i == count - 4)
            leading = false;
        if (i == count - 3) {
            FUN_00105470(self->GetSprite(i), false);
            SetFrame(self->GetSprite(i), self->point_frame);
        } else if (i == count - 2) {
            FUN_00105470(self->GetSprite(i), false);
            SetFrame(self->GetSprite(i), self->zero_frame + tenths);
        } else if (i == count - 1) {
            FUN_00105470(self->GetSprite(i), false);
            SetFrame(self->GetSprite(i), self->zero_frame + hundredths);
        } else {
            int digit = DigitAt(whole, count - i - 3);
            FUN_00105470(self->GetSprite(i), digit == 0 && leading);
            SetFrame(self->GetSprite(i), self->zero_frame + digit);
            if (digit != 0 || i == count - 4) {
                leading = false;
                if (sign && i - 1 >= 0) {
                    PutSign(self, i - 1, FRAME_PLUS);
                    first = i - 1;
                    drawn++;
                    Advance(self, i, x);
                }
            }
        }
        if (!(self->GetSprite(i)->flags & 3)) {
            if (first < 0)
                first = i;
            drawn++;
            Advance(self, i, x);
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
    int j;
    self->GetSprite(0)->x0 = self->x;
    self->Check(0);
    NumberDigit **items = self->items;
    short left = x + items[0]->x0 + self->gap / 2;
    self->Check(0);
    short top = items[0]->y0;
    for (j = first; j < first + drawn; j++) {
        self->Check(j);
        items[(unsigned)j]->MoveX(left);
        self->GetSprite(j)->MoveY(top);
        NumberDigit *digit = self->GetSprite(j);
        short width = self->point_frame == digit->frame ? digit->Width() : self->width;
        self->GetSprite(j)->x1 = width + self->GetSprite(j)->x0;
        self->GetSprite(j)->y1 = self->height + self->GetSprite(j)->y0;
        self->Check(j);
        items = self->items;
        left = self->gap + items[(unsigned)j]->x1;
    }
    if (negative) {
        int before = first - 1;
        if (before >= 0) {
            PutSign(self, before, FRAME_MINUS);
            FUN_001055d8(self->GetSprite(before));
            NumberDigit *digit = self->GetSprite(before);
            short width = self->point_frame == digit->frame ? digit->Width() : self->width;
            short left = self->GetSprite(before + 1)->x0 - width;
            self->GetSprite(before)->MoveTo(left, top);
        }
    }
}
