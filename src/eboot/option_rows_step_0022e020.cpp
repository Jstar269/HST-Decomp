/* HSTMATCH module=EBOOT.BIN start=0x0022e020 end=0x0022e64c symbol=FUN_0022e020 lang=c++ rodata=0x002c9b74 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/option_rows.h"
#include "hst/pad_state.h"

extern "C" {
extern PadState *DAT_002cfc8c;
extern const int DAT_002f3330[];        /* row of each line of the full list */
extern const int DAT_002f3364[];        /* the same for the short list */
extern const int DAT_002f33b8[];        /* help text of each choice of row 2 */
extern int DAT_002f3588;                /* lowest values of the clamps (0) */
extern int DAT_002f358c;
extern int DAT_002f3590;
extern int DAT_002f3594;
extern char DAT_0034179c[];
void FUN_00054554(ChoiceList *, char flag);
void FUN_000d5304(ChoiceList *, const int *first, const int *last, ChoiceTag);
int FUN_000fe430(void);
void FUN_00110a78(HelpLine *, const char *text, int force);
void FUN_001b1c44(char *, int);
unsigned char FUN_001fe080(int *repeat, int button, int blocked);
const char *FUN_001fea10(int bank, int group, int index);
void FUN_0022d49c(OptionRows *);
void FUN_0022fcdc(OptionRows *, int state);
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
extern "C" void FUN_0022e020(OptionRows *self)
{
    int row = self->shortList ? DAT_002f3364[self->cursor] : DAT_002f3330[self->cursor];
    ChoiceList list;
    ChoiceTag tag;
    list.data = 0;
    list.size = 0;
    list.cap = 0;
    FUN_000d5304(&list, self->choices[row].data, self->choices[row].data + self->choices[row].size, tag);
    int *value = &self->value[row];
    int old = *value;
    int count;
    if (self->shortList) {
        count = 6;
    } else {
        count = -!(FUN_000fe430() != 0);
        count += OPTION_ROWS;
    }
    unsigned char enabled = self->enabled[row];
    unsigned char up = FUN_001fe080(&self->repeat[0], 0x10, 0x300);
    unsigned char down = FUN_001fe080(&self->repeat[1], 0x40, 0x300);
    if (up) {
        self->cursor = Clamp(self->cursor - 1, DAT_002f3588, count - 1);
        Scroll(self, self->cursor);
        FUN_00054554(&list, 0);
        return;
    }
    if (down) {
        self->cursor = Clamp(self->cursor + 1, DAT_002f358c, count - 1);
        Scroll(self, self->cursor);
        FUN_00054554(&list, 0);
        return;
    }
    if (!up && !down && DAT_002cfc8c->byte8b.st1 != 0 && DAT_002cfc8c->byte8b.st2 != 0 && enabled && row == ROW_NUMBER) {
        FUN_0022d49c(self);
        FUN_00054554(&list, 0);
        return;
    }
    unsigned char left = FUN_001fe080(&self->repeat[2], 0x80, 0x300);
    unsigned char right = FUN_001fe080(&self->repeat[3], 0x20, 0x300);
    unsigned char trigL = FUN_001fe080(&self->repeat[4], 0x100, 0);
    unsigned char trigR = FUN_001fe080(&self->repeat[5], 0x200, 0);
    if (enabled) {
        if (left) {
            if (row == ROW_NUMBER) {
                *value -= 1;
            } else {
                *value = ClampIndex(*value - 1, DAT_002f3590, list.size - 1);
                if (row == ROW_STAGE && self->help != 0)
                    FUN_00110a78(self->help, FUN_001fea10(18, 19, DAT_002f33b8[*value]), 0);
            }
        } else if (right) {
            if (row == ROW_NUMBER) {
                *value += 1;
            } else {
                *value = ClampIndex(*value + 1, DAT_002f3594, list.size - 1);
                if (row == ROW_STAGE && self->help != 0)
                    FUN_00110a78(self->help, FUN_001fea10(18, 19, DAT_002f33b8[*value]), 0);
            }
        } else if (trigL) {
            if (row == ROW_NUMBER)
                *value -= 10;
        } else if (trigR) {
            if (row == ROW_NUMBER)
                *value += 10;
        } else if (DAT_002cfc8c->byte8b.st1 == 0) {
            switch (row) {
            case 4:
                FUN_0022fcdc(self, 2);
                FUN_001b1c44(DAT_0034179c, 3);
                break;
            case 6:
                FUN_0022fcdc(self, 3);
                break;
            case 5:
                FUN_0022fcdc(self, 4);
                break;
            case 7:
                FUN_0022fcdc(self, 5);
                break;
            case 3:
                FUN_0022fcdc(self, 1);
                FUN_001b1c44(DAT_0034179c, 3);
                break;
            case 10:
                FUN_0022fcdc(self, 6);
                FUN_001b1c44(DAT_0034179c, 3);
                break;
            case 11:
                FUN_0022fcdc(self, 7);
                FUN_001b1c44(DAT_0034179c, 3);
                break;
            case 12:
                FUN_0022fcdc(self, 8);
                FUN_001b1c44(DAT_0034179c, 3);
                break;
            }
        }
        if (old != *value)
            FUN_001b1c44(DAT_0034179c, 1);
    }
    FUN_00054554(&list, 0);
}
