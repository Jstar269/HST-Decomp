/* HSTMATCH module=EBOOT.BIN start=0x00125228 end=0x00125230 symbol=FUN_00125228 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

ActorChild *FUN_00125228(ActorState *self)
{
  return self->children[2];
}
