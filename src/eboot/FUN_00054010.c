/* HSTMATCH module=EBOOT.BIN start=0x00054010 end=0x00054058 symbol=FUN_00054010 lang=c99 */
/* Clone of src/sharing_main/FUN_00054b5c.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the resource and its reader are types of hst/model.h, and the reader's address is passed on; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Bounds;

extern BlockSlot *FUN_0002e7d0(BlockReader *reader);
extern void FUN_00054058(ModelResource *self, struct Bounds *out, const void *corners);

void FUN_00054010(ModelResource *self, struct Bounds *out)
{
  BlockSlot *slot = FUN_0002e7d0(&self->data->reader);

  FUN_00054058(self, out, slot->ptr);
}
