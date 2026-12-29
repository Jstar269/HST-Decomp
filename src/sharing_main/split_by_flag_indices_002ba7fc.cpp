/* HSTMATCH module=hstp_trans_main.prx start=0x002ba7fc end=0x002ba93c symbol=FUN_002ba7fc lang=c++ */
/* Clone of src/eboot/split_by_flag_indices_002ab040.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): one loop counter; types of hst/online_history.h; clear() of the list class; exact match verified; names and types await human review. */
#include "hst/online_history.h"

struct Tag {};
struct Alloc {};
struct IntVec;
extern "C" void FUN_0005505c(IntVec *, const int *, Tag);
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
            FUN_0005505c(this, &x, Tag());
        }
    }
};
struct FlagLists {
    char pad[0x30ec];
    IntVec by_flag[2]; /* 0x30ec indices of items with the flag set / clear */
};
extern Save *DAT_003ea8e8;
extern "C" {
int FUN_002bec5c(History *);
Match *FUN_002bec6c(History *, int);
}

/* Clear both index lists, then sort every item index into the list for its flag. */
extern "C" void FUN_002ba7fc(FlagLists *self)
{
    for (int i = 0; i < 2; i++)
        self->by_flag[i].clear();
    History *list = &DAT_003ea8e8->history;
    for (int i = 0; i < FUN_002bec5c(list); i++) {
        if (FUN_002bec6c(list, i)->won)
            self->by_flag[0].push_back(i, Tag());
        else
            self->by_flag[1].push_back(i, Tag());
    }
}
