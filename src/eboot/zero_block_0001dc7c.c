/* HSTMATCH module=EBOOT.BIN start=0x0001dc7c end=0x0001dce4 symbol=FUN_0001dc7c lang=c99 */
/* Clone of src/sharing_main/zero_block_0001d8c8.c (hstclone.py tag u6cr5e): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: moved pointer declaration/init before the loop counter; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_0001dd24();

u32 * FUN_0001dc7c(u32 *param_1)
{
  u32 *puVar2;
  int iVar1;
  
  puVar2 = param_1;
  iVar1 = 0;
  do {
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = 0;
    puVar2[6] = 0;
    iVar1 = iVar1 + 8;
    puVar2[7] = 0;
    puVar2 = puVar2 + 8;
  } while (iVar1 < 0x30);
  param_1[1] = 0x10;
  FUN_0001dd24(param_1);
  return param_1;
}
