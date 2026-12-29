/* HSTMATCH module=hstp_trans_main.prx start=0x001b1884 end=0x001b1900 symbol=FUN_001b1884 lang=c99 */
/* Clone of src/eboot/FUN_001a42b8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: inverted dispatch condition and widened comparison flag to int; readability pass; exact match verified; names and types await human review. */
#include "hst/slot_select.h"

extern void FUN_00177c64();
extern int FUN_001b1900();

/* pick != 0: apply the second list's selected id (a random one when unset); otherwise restore its cursor. */
void FUN_001b1884(SlotSelect *self,int pick)
{
  int wasUnset;
  int id;
  
  if (pick != 0) {
    id = *self->idTable[self->listCursor.index];
    wasUnset = id == SLOT_SELECT_ID_NONE;
    if (wasUnset) {
      id = FUN_001b1900();
    }
    FUN_00177c64(id,wasUnset);
  }
  else {
    self->listCursor.row = self->listCursorSaved.row;
    self->listCursor.index = self->listCursorSaved.index;
    self->listCursor.top = self->listCursorSaved.top;
  }
}
