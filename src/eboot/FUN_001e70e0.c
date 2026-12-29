/* HSTMATCH module=EBOOT.BIN start=0x001e70e0 end=0x001e70e8 symbol=FUN_001e70e0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/result_scene.h"

extern void FUN_0021dbfc(struct ResultPart *part);

void FUN_001e70e0(ResultScene *self)
{
  FUN_0021dbfc(self->part1d64);
}
