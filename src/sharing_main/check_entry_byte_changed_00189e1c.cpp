/* HSTMATCH module=hstp_trans_main.prx start=0x00189e1c end=0x00189ea0 symbol=FUN_00189e1c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): slot manager types of hst/slot_mgr.h and plain nested tests; exact match verified; names and types await human review. */
/* Gives slot `idx` the byte `v` unless the lookup rejects the slot; returns 1 when the slot did not take it. */
#include "hst/slot_mgr.h"

extern "C" void FUN_000942c8(void *, unsigned);
extern "C" int FUN_0020d154(void *, int, int);

extern "C" int FUN_00189e1c(SlotMgr *self, int idx, unsigned v)
{
    if (FUN_0020d154(self->sub2e4, idx, 0) == 0) {
        SlotEntry *entry = self->entries[idx];
        FUN_000942c8(entry->sub, v);
        if ((unsigned char)v != entry->unk85)
            return 1;
    }
    return 0;
}
