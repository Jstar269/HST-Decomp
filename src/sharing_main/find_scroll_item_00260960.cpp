/* HSTMATCH module=hstp_trans_main.prx start=0x00260960 end=0x00260a6c symbol=FUN_00260960 lang=c++ */
/* Clone of src/eboot/find_scroll_item_0025060c.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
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
int FUN_00261018(ScrollListObj *self);
void FUN_00261040(ScrollListObj *self, int idx);
}

extern "C" void FUN_00260960(ScrollListObj *self)
{
    int target_id;
    if (FUN_00261018(self) != 0)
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
            FUN_00261040(self, i);
            return;
        }
        cursor.p++;
        i++;
    }
}
