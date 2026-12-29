/* HSTMATCH module=hstp_trans_main.prx start=0x001a572c end=0x001a5734 symbol=FUN_001a572c lang=c99 */
/* Clone of src/eboot/FUN_00198d28.c (hstclone.py tag x23): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member holds a function, as the caller passes one; the type is shared; exact match verified; names and types await human review. */
#include "hst/scene_hooks.h"

void FUN_001a572c(SceneHooks *self, SceneFn fn)
{
  self->unk98 = fn;
}
