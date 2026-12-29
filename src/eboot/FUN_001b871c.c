/* HSTMATCH module=EBOOT.BIN start=0x001b871c end=0x001b8754 symbol=FUN_001b871c lang=c99 */
/* Clone of src/sharing_main/FUN_001c6408.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the object comes from its shared header; prototypes in place of casts; exact match verified; names and types await human review. */
#include "hst/state_obj.h"

extern char DAT_0034179c[];
extern int FUN_001b1f84(void *sound, int *handle);

/* Releases the handle at 0x68 and clears the two values that belong to it. */
void FUN_001b871c(StateObj *self)
{
  FUN_001b1f84(DAT_0034179c, &self->handle68);
  self->unk74 = 0;
  self->unk70 = 0;
}
