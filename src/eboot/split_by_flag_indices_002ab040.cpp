/* HSTMATCH module=EBOOT.BIN start=0x002ab040 end=0x002ab180 symbol=FUN_002ab040 lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): one loop counter; types of hst/online_history.h; clear() of the list class; exact match verified; names and types await human review. */
#include "hst/online_history.h"

struct Tag {};
struct Alloc {};
struct IntVec;
extern "C" void FUN_00054510(IntVec *, const int *, Tag);
struct IntVec {
    int *data;
    unsigned size;
    unsigned cap;
    void clear() { shrink(size, Alloc()); }
    void shrink(int n, Alloc) { size -= n; }
    void push_back(const int &x, Tag) {
        if (size < cap) {
            size++;
            data[size - 1] = x;
        } else {
            FUN_00054510(this, &x, Tag());
        }
    }
};
struct FlagLists {
    char pad[0x30ec];
    IntVec by_flag[2]; /* 0x30ec indices of items with the flag set / clear */
};
extern Save *DAT_003415a8;
extern "C" {
int FUN_002af31c(History *);
Match *FUN_002af32c(History *, int);
}

/* Clear both index lists, then sort every item index into the list for its flag. */
extern "C" void FUN_002ab040(FlagLists *self)
{
    for (int i = 0; i < 2; i++)
        self->by_flag[i].clear();
    History *list = &DAT_003415a8->history;
    for (int i = 0; i < FUN_002af31c(list); i++) {
        if (FUN_002af32c(list, i)->won)
            self->by_flag[0].push_back(i, Tag());
        else
            self->by_flag[1].push_back(i, Tag());
    }
}
