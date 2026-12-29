/* HSTMATCH module=hstp_trans_main.prx start=0x000f2684 end=0x000f2754 symbol=FUN_000f2684 lang=c++ */
/* Clone of src/eboot/clear_two_arrays_000ecfbc.cpp (hstclone.py tag c064507): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the prints and records of FootprintMgr, walked with the iterators of their vectors; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#include "hst/footprint_mgr.h"

/* Takes all prints off the court and sets the record of every player to wait. */
extern "C" void FUN_000f2684(FootprintMgr *self)
{
    for (FootIter<FootPrint> it = self->prints.begin(); it != self->prints.end(); ++it)
        it->kind = FOOT_KIND_NONE;
    for (FootIter<FootRecord> it = self->records.begin(); it != self->records.end(); ++it)
        it->state = 2;
}
