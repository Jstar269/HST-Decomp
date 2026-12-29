/* HSTMATCH module=hstp_trans_main.prx start=0x001fcd4c end=0x001fcd94 symbol=FUN_001fcd4c lang=c++ */
/* Clone of src/eboot/array_init_001ee950.cpp (hstclone.py tag c22rt2s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
#include "hst/types.h"

struct PtrVector;
extern "C" void FUN_000c78a8(PtrVector *self, u32 count);

struct PtrVector {
    u32 first;
    u32 last;
    u32 cap;
    void reserve(u32 count)
    {
        if (cap < count)
            FUN_000c78a8(this, count);
    }
};

struct Owner {
    char pad00[0x28];
    PtrVector items;        /* 0x28 */
};

extern "C" Owner *FUN_001fcd4c(Owner *self)
{
    PtrVector *v = &self->items;
    v->first = 0;
    v->last = 0;
    v->cap = 0;
    v->reserve(4);
    return self;
}
