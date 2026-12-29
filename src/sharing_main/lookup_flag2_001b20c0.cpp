/* HSTMATCH module=hstp_trans_main.prx start=0x001b20c0 end=0x001b2140 symbol=FUN_001b20c0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the number lists of hst/slot_select.h in place of a raw second read of the count; exact match verified; names and types await human review. */
#pragma opt_strength_reduction off

#include "hst/adhoc_net.h"
#include "hst/slot_select.h"

enum { ID_WANTED = 2 };

extern "C" AdhocNet *DAT_003e1e04;

/* Whether the flag that goes with id 2 is set (0 when the id is not in the list); always 1 online while the flag of the
   net object at 0x178 is clear. FUN_001b2140 is the same for any id. */
extern "C" int FUN_001b20c0(SlotSelect *self)
{
    if (self->online != 0) {
        if (DAT_003e1e04->unk178 == 0)
            return 1;
    }
    unsigned i = 0;
    if (self->ids.size() != 0) {
        do {
            if (self->ids[i] == ID_WANTED)
                return self->flags[i] != 0;
            i++;
        } while (i < self->ids.size());
    }
    return 0;
}
