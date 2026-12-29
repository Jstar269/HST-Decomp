/* HSTMATCH module=hstp_trans_main.prx start=0x00260adc end=0x00260c00 symbol=FUN_00260adc lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): used ScrollListObj for the cursor and both candidate indices; exact match verified; names and types await human review. */
/* Moves a 16-row list cursor by delta: inside the window only the row (+0x35c) changes; past the top or bottom
   edge the row is pinned (0 / 15) and the first visible index (+0x364) is taken from +0x300 or +0x2fc (chosen by
   FUN_00261018) and clamped between the global minimum DAT_003a56b4 / DAT_003a56b8 and count (+0x308) - 16.
   FUN_00260c08 then refreshes the list. Names provisional. */
#include "hst/scroll_list_obj.h"
extern "C" {
extern int DAT_003a56b4;
extern int DAT_003a56b8;
int FUN_00261018(ScrollListObj *self);
void FUN_00260c08(ScrollListObj *self);
}
static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}
extern "C" void FUN_00260adc(ScrollListObj *self, int delta)
{
    int max;
    if (self->count < SCROLL_LIST_ROWS) {
        max = 0;
    } else {
        max = self->count - SCROLL_LIST_ROWS;
    }
    if (delta < 0) {
        int row = self->row + delta;
        if (row < 0) {
            self->row = 0;
            self->top = FUN_00261018(self) != 0 ? self->unk300 : self->unk2fc;
            self->top = Clamp(self->top, DAT_003a56b4, max);
        } else {
            self->row = row;
        }
    } else {
        int row = self->row + delta;
        if (row > SCROLL_LIST_ROWS - 1) {
            self->row = SCROLL_LIST_ROWS - 1;
            self->top = (FUN_00261018(self) != 0 ? self->unk300 : self->unk2fc) - (SCROLL_LIST_ROWS - 1);
            self->top = Clamp(self->top, DAT_003a56b8, max);
        } else {
            self->row = row;
        }
    }
    FUN_00260c08(self);
}
