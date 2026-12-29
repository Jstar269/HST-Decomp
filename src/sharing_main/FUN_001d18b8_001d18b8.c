/* HSTMATCH module=hstp_trans_main.prx start=0x001d18b8 end=0x001d1978 symbol=FUN_001d18b8 lang=c99 */
/* Clone of src/eboot/FUN_001c352c_001c352c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the byte-check return and float/pointer helper arguments; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/menu_state.h"

extern u32 DAT_003ea8ec;
extern u32 DAT_003ea914;
extern void *DAT_003f344c;
extern void FUN_00108f54();
extern int FUN_001204dc();
extern u32 FUN_001205f0();
extern void FUN_0019cdc8();
extern void FUN_001d5124(float,void *,int);
extern void FUN_001d8ec4();
extern void FUN_001dbab4();
extern void FUN_001dbf68();

void FUN_001d18b8(MenuState *self)
{
  int result;
  
  result = FUN_001204dc(DAT_003ea8ec);
  if (result != 0) {
    FUN_00108f54(DAT_003ea8ec,1);
    result = FUN_001205f0(DAT_003ea8ec);
    if (result == 0) {
      FUN_001d8ec4(self->parent);
      self->unke8 = 1;
      self->unkf0 = 0;
      FUN_0019cdc8(DAT_003ea914,3);
      FUN_001dbf68(self,8,1);
      FUN_001dbab4(self->parent);
    }
    else {
      FUN_001dbf68(self,0,1);
      FUN_001d5124(1.0f,DAT_003f344c,1);
    }
  }
}
