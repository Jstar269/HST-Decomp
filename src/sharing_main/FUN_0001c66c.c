/* HSTMATCH module=hstp_trans_main.prx start=0x0001c66c end=0x0001c684 symbol=FUN_0001c66c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the second parameter is there again and goes on to the callee; the object is the LoaderObj of hst/loader_obj.h; exact match verified; names and types await human review. */
#include "hst/loader_obj.h"

extern char DAT_003b3e6c[];
extern void FUN_0001bc2c(void *archive, const void *data);

/* Opens an archive that is linked into the program. */
void FUN_0001c66c(LoaderObj *self, const void *data)
{
  self->result = 1;
  self->loaded = 1;
  FUN_0001bc2c(DAT_003b3e6c, data);
}
