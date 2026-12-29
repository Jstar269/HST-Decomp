/* HSTMATCH module=hstp_trans_main.prx start=0x000c0ea0 end=0x000c0ea8 symbol=FUN_000c0ea0 lang=c99 */
/* Clone of src/eboot/FUN_000bd924.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the AdhocNet of hst/adhoc_net.h, whose word 0x284 is a function; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

void FUN_000c0ea0(AdhocNet *self, void (*callback)(void))
{
  self->unk284 = callback;
}
