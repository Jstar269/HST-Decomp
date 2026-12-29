/* HSTMATCH module=EBOOT.BIN start=0x00125218 end=0x00125220 symbol=FUN_00125218 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

ActorChild *FUN_00125218(ActorState *self)
{
  return self->children[0];
}
