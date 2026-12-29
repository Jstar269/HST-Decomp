/* HSTMATCH module=EBOOT.BIN start=0x00198de8 end=0x00198df0 symbol=FUN_00198de8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member holds a function, as the caller passes one; the type is shared; exact match verified; names and types await human review. */
#include "hst/scene_hooks.h"

void FUN_00198de8(SceneHooks *self, SceneFn fn)
{
  self->unkc4 = fn;
}
