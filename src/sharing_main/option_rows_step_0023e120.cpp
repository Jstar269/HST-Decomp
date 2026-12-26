/* HSTMATCH module=hstp_trans_main.prx start=0x0023e120 end=0x0023e74c symbol=FUN_0023e120 lang=c++ rodata=0x002da134 */
/* Reconstruction by an AI agent: port of option_rows_step_0022e020.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/option_rows.h"
#include "hst/pad_state.h"

extern "C" {
extern PadState *DAT_003751d4;
extern const int DAT_0039bbf4[];        /* row of each line of the full list */
extern const int DAT_0039bc28[];        /* the same for the short list */
extern const int DAT_0039bc7c[];        /* help text of each choice of row 2 */
extern int DAT_0039be4c;                /* lowest values of the clamps (0) */
extern int DAT_0039be50;
extern int DAT_0039be54;
extern int DAT_0039be58;
extern char DAT_003eaad8[];
void FUN_000550a0(ChoiceList *, char flag);
void FUN_000d8ff4(ChoiceList *, const int *first, const int *last, ChoiceTag);
int FUN_00103cc8(void);
void FUN_0011988c(HelpLine *, const char *text, int force);
void FUN_001bfc3c(char *, int);
unsigned char FUN_0020c850(int *repeat, int button, int blocked);
const char *FUN_0020d1e0(int bank, int group, int index);
void FUN_0023d59c(OptionRows *);
void FUN_0023fddc(OptionRows *, int state);
}

enum { ROW_STAGE = 2, ROW_NUMBER = 4 };

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline int ClampIndex(const int &v, const int &lo, const unsigned &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

static inline void Scroll(OptionRows *self, int cursor)
{
    if (self->top + OPTION_ROWS_SHOWN < cursor)
        self->top = cursor - OPTION_ROWS_SHOWN;
    else if (cursor < self->top)
        self->top = cursor;
    self->shown = self->cursor - self->top;
}

/* Reads the pad: up and down move the cursor, left, right and the triggers change the row's value, and the decide
   button opens the page of the rows that have one. */
extern "C" void FUN_0023e120(OptionRows *self)
{
    int row = self->shortList ? DAT_0039bc28[self->cursor] : DAT_0039bbf4[self->cursor];
    ChoiceList list;
    ChoiceTag tag;
    list.data = 0;
    list.size = 0;
    list.cap = 0;
    FUN_000d8ff4(&list, self->choices[row].data, self->choices[row].data + self->choices[row].size, tag);
    int *value = &self->value[row];
    int old = *value;
    int count;
    if (self->shortList) {
        count = 6;
    } else {
        count = -!(FUN_00103cc8() != 0);
        count += OPTION_ROWS;
    }
    unsigned char enabled = self->enabled[row];
    unsigned char up = FUN_0020c850(&self->repeat[0], 0x10, 0x300);
    unsigned char down = FUN_0020c850(&self->repeat[1], 0x40, 0x300);
    if (up) {
        self->cursor = Clamp(self->cursor - 1, DAT_0039be4c, count - 1);
        Scroll(self, self->cursor);
        FUN_000550a0(&list, 0);
        return;
    }
    if (down) {
        self->cursor = Clamp(self->cursor + 1, DAT_0039be50, count - 1);
        Scroll(self, self->cursor);
        FUN_000550a0(&list, 0);
        return;
    }
    if (!up && !down && DAT_003751d4->byte8b.st1 != 0 && DAT_003751d4->byte8b.st2 != 0 && enabled && row == ROW_NUMBER) {
        FUN_0023d59c(self);
        FUN_000550a0(&list, 0);
        return;
    }
    unsigned char left = FUN_0020c850(&self->repeat[2], 0x80, 0x300);
    unsigned char right = FUN_0020c850(&self->repeat[3], 0x20, 0x300);
    unsigned char trigL = FUN_0020c850(&self->repeat[4], 0x100, 0);
    unsigned char trigR = FUN_0020c850(&self->repeat[5], 0x200, 0);
    if (enabled) {
        if (left) {
            if (row == ROW_NUMBER) {
                *value -= 1;
            } else {
                *value = ClampIndex(*value - 1, DAT_0039be54, list.size - 1);
                if (row == ROW_STAGE && self->help != 0)
                    FUN_0011988c(self->help, FUN_0020d1e0(18, 19, DAT_0039bc7c[*value]), 0);
            }
        } else if (right) {
            if (row == ROW_NUMBER) {
                *value += 1;
            } else {
                *value = ClampIndex(*value + 1, DAT_0039be58, list.size - 1);
                if (row == ROW_STAGE && self->help != 0)
                    FUN_0011988c(self->help, FUN_0020d1e0(18, 19, DAT_0039bc7c[*value]), 0);
            }
        } else if (trigL) {
            if (row == ROW_NUMBER)
                *value -= 10;
        } else if (trigR) {
            if (row == ROW_NUMBER)
                *value += 10;
        } else if (DAT_003751d4->byte8b.st1 == 0) {
            switch (row) {
            case 4:
                FUN_0023fddc(self, 2);
                FUN_001bfc3c(DAT_003eaad8, 3);
                break;
            case 6:
                FUN_0023fddc(self, 3);
                break;
            case 5:
                FUN_0023fddc(self, 4);
                break;
            case 7:
                FUN_0023fddc(self, 5);
                break;
            case 3:
                FUN_0023fddc(self, 1);
                FUN_001bfc3c(DAT_003eaad8, 3);
                break;
            case 10:
                FUN_0023fddc(self, 6);
                FUN_001bfc3c(DAT_003eaad8, 3);
                break;
            case 11:
                FUN_0023fddc(self, 7);
                FUN_001bfc3c(DAT_003eaad8, 3);
                break;
            case 12:
                FUN_0023fddc(self, 8);
                FUN_001bfc3c(DAT_003eaad8, 3);
                break;
            }
        }
        if (old != *value)
            FUN_001bfc3c(DAT_003eaad8, 1);
    }
    FUN_000550a0(&list, 0);
}
