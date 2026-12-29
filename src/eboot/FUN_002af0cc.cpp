/* HSTMATCH module=EBOOT.BIN start=0x002af0cc end=0x002af0d4 symbol=FUN_002af0cc lang=c++ */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member comes from the history header; exact match verified; names and types await human review. */
#include "hst/online_history.h"

extern "C" int FUN_002af0cc(const History *self)
{
  return self->wins;
}
