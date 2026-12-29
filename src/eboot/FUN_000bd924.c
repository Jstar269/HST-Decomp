/* HSTMATCH module=EBOOT.BIN start=0x000bd924 end=0x000bd92c symbol=FUN_000bd924 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object is the AdhocNet of hst/adhoc_net.h, whose word 0x284 is a function; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"

void FUN_000bd924(AdhocNet *self, void (*callback)(void))
{
  self->unk284 = callback;
}
