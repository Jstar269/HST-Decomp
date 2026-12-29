/* HSTMATCH module=EBOOT.BIN start=0x0021e2d4 end=0x0021e4cc symbol=FUN_0021e2d4 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): loops over the layers and the digit rows, the digits set in a function of their own; exact match verified; names and types await human review. */
/* Derived from a generated candidate (tag: a1) */
#include "hst/digit_panel.h"

/* First pictures of the two digits of one layer. */
struct DigitPictures {
    int unk00;
    int unk04;
    int tens;       /* 0x08 */
    int unk0c;
    int unk10;
    int ones;       /* 0x14 */
    char pad18[0x48 - 0x18];
};

enum { BLANK_DIGIT = 10, NO_NUMBER = -1 };

extern "C" {
extern DigitPictures DAT_002f0694[];
void FUN_000ffb3c(PaneItem *item, bool hidden);
}

static inline void SetPicture(PaneItem *item, int picture)
{
    item->unk24 = picture;
    item->unk28 = picture;
}

/* Shows entry `index` as a number from 1 on, or the blank digit for NO_NUMBER. */
static inline void ShowNumber(DigitPanel *self, int index)
{
    if (index != NO_NUMBER)
        self->value = index + 1;
    for (int i = 0; i < DIGIT_PANEL_ROWS; i++) {
        if (index == NO_NUMBER) {
            FUN_000ffb3c(self->row[i].tens, 1);
            SetPicture(self->row[i].ones, BLANK_DIGIT + DAT_002f0694[i].ones);
        } else {
            FUN_000ffb3c(self->row[i].tens, self->value < 10 || i != self->cursor);
            SetPicture(self->row[i].tens, self->value / 10 + DAT_002f0694[i].tens);
            SetPicture(self->row[i].ones, self->value % 10 + DAT_002f0694[i].ones);
        }
    }
}

static inline void Select(LayerGroup *group, int cursor)
{
    group->cur = cursor;
    for (int i = 0; i < DIGIT_PANEL_ROWS; i++)
        group->layer[i]->set_hidden(1);
    group->layer[group->cur]->set_hidden(0);
}

/* Select layer `cursor` (show it, hide the others) and refresh that layer's two digits from `value`. */
extern "C" void FUN_0021e2d4(DigitPanel *self, int cursor)
{
    self->cursor = cursor;
    Select(self->group, cursor);
    for (int i = 0; i < DIGIT_PANEL_ROWS; i++) {
        self->layer[i]->set_hidden(i != self->cursor);
        if (i == self->cursor)
            ShowNumber(self, self->value - 1);
    }
    self->unk1d4 = (self->cursor == 2) ? 84.0f : 95.0f;
}
