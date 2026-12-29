/* HSTMATCH module=hstp_trans_main.prx start=0x00054b5c end=0x00054ba4 symbol=FUN_00054b5c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the resource and its reader are types of hst/model.h, and the reader's address is passed on; exact match verified; names and types await human review. */
#include "hst/model.h"

struct Bounds;

extern BlockSlot *FUN_0002e7f8(BlockReader *reader);
extern void FUN_00054ba4(ModelResource *self, struct Bounds *out, const void *corners);

void FUN_00054b5c(ModelResource *self, struct Bounds *out)
{
  BlockSlot *slot = FUN_0002e7f8(&self->data->reader);

  FUN_00054ba4(self, out, slot->ptr);
}
