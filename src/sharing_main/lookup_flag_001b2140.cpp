/* HSTMATCH module=hstp_trans_main.prx start=0x001b2140 end=0x001b2194 symbol=FUN_001b2140 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the number lists of hst/slot_select.h in place of a raw second read of the count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/slot_select.h"

/* Whether the flag that goes with `id` is set; 0 when the id is not in the list. */
extern "C" int FUN_001b2140(SlotSelect *self, int id)
{
    unsigned i = 0;
    if (self->ids.size() != 0) {
        do {
            if (id == self->ids[i])
                return self->flags[i] != 0;
            i++;
        } while (i < self->ids.size());
    }
    return 0;
}
