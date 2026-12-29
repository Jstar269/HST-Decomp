/* HSTMATCH module=hstp_trans_main.prx start=0x001d1978 end=0x001d19d8 symbol=FUN_001d1978 lang=c99 */
/* Clone of src/eboot/FUN_001c35ec.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed FUN_0023569c as int instead of a byte result; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/menu_state.h"

extern u32 DAT_003f3610;
extern void FUN_001dbf68();
extern void FUN_00235654();
extern u32 FUN_0023568c();
extern int FUN_0023569c();

void FUN_001d1978(MenuState *self)
{
  int ready;
  u32 value;
  
  ready = FUN_0023569c(DAT_003f3610);
  if (ready != 0) {
    value = FUN_0023568c(DAT_003f3610);
    self->unkf4 = value;
    FUN_00235654(DAT_003f3610);
    FUN_001dbf68(self,0,1);
  }
}
