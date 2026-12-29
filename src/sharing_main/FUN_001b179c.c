/* HSTMATCH module=hstp_trans_main.prx start=0x001b179c end=0x001b17f0 symbol=FUN_001b179c lang=c99 */
/* Clone of src/eboot/FUN_001a41d0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: inverted dispatch condition; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_select.h"

extern void FUN_00177b5c();

/* restore == 0: put the saved cursor back; otherwise act on the selected slot's id. */
void FUN_001b179c(SlotSelect *self,int restore)
{
  if (restore != 0) {
    FUN_00177b5c(*self->slots[self->cursor.index]);
  }
  else {
    self->cursor.row = self->cursorSaved.row;
    self->cursor.index = self->cursorSaved.index;
    self->cursor.top = self->cursorSaved.top;
  }
}
