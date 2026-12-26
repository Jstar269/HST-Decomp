/* HSTMATCH module=hstp_trans_main.prx start=0x001d1978 end=0x001d19d8 symbol=FUN_001d1978 lang=c99 */
/* Clone of src/eboot/FUN_001c35ec.c (hstclone.py tag u6cr3s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed FUN_0023569c as int instead of a u8 result; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_003f3610;
extern void FUN_001dbf68();
extern void FUN_00235654();
extern u32 FUN_0023568c();
extern int FUN_0023569c();

void FUN_001d1978(int param_1)
{
  int iVar1;
  u32 uVar2;
  
  iVar1 = FUN_0023569c(DAT_003f3610);
  if (iVar1 != 0) {
    uVar2 = FUN_0023568c(DAT_003f3610);
    *(u32 *)(param_1 + 0xf4) = uVar2;
    FUN_00235654(DAT_003f3610);
    FUN_001dbf68(param_1,0,1);
  }
}
