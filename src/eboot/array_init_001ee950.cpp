/* HSTMATCH module=EBOOT.BIN start=0x001ee950 end=0x001ee998 symbol=FUN_001ee950 lang=c++ */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the vector member with its inline reserve; exact match verified; names and types await human review. */
#include "hst/types.h"

struct PtrVector;
extern "C" void FUN_000c4040(PtrVector *self, u32 count);

struct PtrVector {
    u32 first;
    u32 last;
    u32 cap;
    void reserve(u32 count)
    {
        if (cap < count)
            FUN_000c4040(this, count);
    }
};

struct Owner {
    char pad00[0x28];
    PtrVector items;        /* 0x28 */
};

extern "C" Owner *FUN_001ee950(Owner *self)
{
    PtrVector *v = &self->items;
    v->first = 0;
    v->last = 0;
    v->cap = 0;
    v->reserve(4);
    return self;
}
