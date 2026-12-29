/* HSTMATCH module=hstp_trans_main.prx start=0x001b1a18 end=0x001b1a70 symbol=FUN_001b1a18 lang=c99 */
/* Clone of src/eboot/set_current_id_001a444c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag p128a) corrected by an AI agent: FUN_00177c64 takes an int first parameter (no seh, the short cast dropped); readability pass; exact match verified; names and types await human review. */
#include "hst/slot_select.h"

extern int FUN_001776f8(void);
extern void FUN_00177c64(int id,u8 wasUnset);

/* Apply the second list's selected id; a random one when it is unset. */
void FUN_001b1a18(SlotSelect *self)
{
  bool wasUnset;
  int id;
  
  id = *self->idTable[self->listCursor.index];
  wasUnset = id == SLOT_SELECT_ID_NONE;
  if (wasUnset) {
    id = FUN_001776f8();
  }
  FUN_00177c64(id,(u8)(wasUnset));
}
