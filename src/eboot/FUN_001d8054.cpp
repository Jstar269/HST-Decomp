/* HSTMATCH module=EBOOT.BIN start=0x001d8054 end=0x001d806c symbol=FUN_001d8054 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the wheel comes from its shared header; exact match verified; names and types await human review. */
#include "hst/wheel_slots.h"

/* Part of a turn that belongs to one entry of the wheel. */
extern "C" float FUN_001d8054(Wheel *self)
{
  return 6.0f / (float)self->count;
}
