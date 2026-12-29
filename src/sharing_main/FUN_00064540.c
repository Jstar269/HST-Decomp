/* HSTMATCH module=hstp_trans_main.prx start=0x00064540 end=0x00064588 symbol=FUN_00064540 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): initialize the vtable, four flag bytes and trailing word; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

#include "hst/types.h"

extern u8 DAT_003b0368;
extern u32 * FUN_00063e2c();

PaneControl *FUN_00064540(PaneControl *self)
{
  FUN_00063e2c();
  self->vtable = &DAT_003b0368;
  self->unk50 = 0;
  self->unk51 = 0;
  self->unk52 = 0;
  self->unk53 = 0;
  self->unk54 = 0;
  return self;
}
