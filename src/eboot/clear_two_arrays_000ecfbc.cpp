/* HSTMATCH module=EBOOT.BIN start=0x000ecfbc end=0x000ed08c symbol=FUN_000ecfbc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the prints and records of FootprintMgr, walked with the iterators of their vectors; exact match verified; names and types await human review. */
#include "hst/footprint_mgr.h"

/* Takes all prints off the court and sets the record of every player to wait. */
extern "C" void FUN_000ecfbc(FootprintMgr *self)
{
    for (FootIter<FootPrint> it = self->prints.begin(); it != self->prints.end(); ++it)
        it->kind = FOOT_KIND_NONE;
    for (FootIter<FootRecord> it = self->records.begin(); it != self->records.end(); ++it)
        it->state = 2;
}
