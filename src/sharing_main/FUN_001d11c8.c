/* HSTMATCH module=hstp_trans_main.prx start=0x001d11c8 end=0x001d1234 symbol=FUN_001d11c8 lang=c99 */
/* Clone of src/eboot/FUN_001c2e3c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: use the raw integer helper result and explicit early return; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/menu_state.h"
extern u32 DAT_003ea8ec;
extern void FUN_00108f54();
extern int FUN_001204dc();
extern u32 FUN_001205f0();
extern void FUN_001dbf68();

/* State handler: once the dialog at DAT_003ea8ec has an answer, records whether it was 0 and returns to state 0. */
void FUN_001d11c8(MenuState *self)
{
  int answered;
  answered = FUN_001204dc(DAT_003ea8ec);
  if (answered == 0) return;
  FUN_00108f54(DAT_003ea8ec, 1);
  answered = FUN_001205f0(DAT_003ea8ec);
  self->unkb0 = answered == 0;
  FUN_001dbf68(self, 0, 1);
}
