/* HSTMATCH module=EBOOT.BIN start=0x0006367c end=0x000636c4 symbol=FUN_0006367c lang=c99 */
/* Clone of src/sharing_main/FUN_00064540.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): initialize the vtable, four flag bytes and trailing word; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

#include "hst/types.h"

extern u8 DAT_0030709c;
extern u32 * FUN_00062f68();

PaneControl *FUN_0006367c(PaneControl *self)
{
  FUN_00062f68();
  self->vtable = &DAT_0030709c;
  self->unk50 = 0;
  self->unk51 = 0;
  self->unk52 = 0;
  self->unk53 = 0;
  self->unk54 = 0;
  return self;
}
