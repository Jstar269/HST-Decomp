/* HSTMATCH module=EBOOT.BIN start=0x0025a360 end=0x0025a370 symbol=FUN_0025a360 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the queue map comes from its shared header; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/block_deque.h"

/* True while the map holds no entry. */
bool FUN_0025a360(BlockMap *self)
{
  return self->count == 0;
}
