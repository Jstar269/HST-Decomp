/* HSTMATCH module=EBOOT.BIN start=0x0025060c end=0x00250718 symbol=FUN_0025060c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/scroll_list_obj.h"

struct ScrollIterator {
    ScrollItem **p;
    ScrollIterator(ScrollItem **value) : p(value) {}
};

inline bool operator!=(const ScrollIterator &a, const ScrollIterator &b)
{
    return !(a.p == b.p);
}

extern "C" {
int FUN_00250cc4(ScrollListObj *self);
void FUN_00250cec(ScrollListObj *self, int idx);
}

extern "C" void FUN_0025060c(ScrollListObj *self)
{
    int target_id;
    if (FUN_00250cc4(self) != 0)
        target_id = self->At(self->unk300)->id;
    else
        target_id = self->At(self->unk2fc)->id;

    int items_cnt = self->items_cnt;
    int count = self->count;
    ScrollIterator cursor(self->items);
    ScrollIterator finish(cursor.p + items_cnt);
    int i = 0;

    while (cursor != finish) {
        if ((*cursor.p)->id == target_id) {
            if (count < SCROLL_LIST_ROWS + 1) {
                self->row = i;
                self->top = 0;
            } else if (!(i + 12 < count)) {
                self->top = count - SCROLL_LIST_ROWS;
                self->row = i - (count - SCROLL_LIST_ROWS);
            } else if (i - 3 <= 0) {
                self->row = i;
                self->top = 0;
            } else {
                self->row = 3;
                self->top = i - 3;
            }
            FUN_00250cec(self, i);
            return;
        }
        cursor.p++;
        i++;
    }
}
