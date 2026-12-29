/* HSTMATCH module=hstp_trans_main.prx start=0x00093860 end=0x000938e0 symbol=FUN_00093860 lang=c99 */
/* Clone of src/eboot/FUN_00091bc8_00091bc8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1/v0c) corrected by an AI agent: loop form and local declaration order; readability pass; exact match verified; names and types await human review. */
#include "hst/model_set.h"

extern u8 DAT_002ceac0;
extern void FUN_000006e8();
extern void FUN_0009378c();
extern void FUN_00094a98();
extern void FUN_00094c5c();
extern void FUN_0006f6ec();

/* Release the object's resources and return it to its initial state. */
void FUN_00093860(ModelSet *self)
{
  int i;
  u32 *id;
  
  FUN_00094c5c();
  i = 5;
  id = (unsigned int *)(&DAT_002ceac0);
  for (; i >= 0; i--, id--) {
    FUN_00094a98(self,*id);
  }
  if (self->entries != 0) {
    FUN_000006e8(self->entries,FUN_0006f6ec);
    self->entries = 0;
  }
  FUN_0009378c(self);
}
