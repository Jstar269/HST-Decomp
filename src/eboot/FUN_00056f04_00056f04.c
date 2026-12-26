/* HSTMATCH module=EBOOT.BIN start=0x00056f04 end=0x00056f88 symbol=FUN_00056f04 lang=c99 */
/* Clone of src/sharing_main/FUN_00057b58_00057b58.c (hstclone.py tag u5cr2e): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent: typed the helper argument and preserved the zero-or-call result; exact match verified; names and types await human review. */
#include "hst/types.h"

extern int FUN_00010184();
extern u32 FUN_0002fe08(int param_1);
extern void FUN_00056f88();
extern void FUN_000578c0();
extern void FUN_00057d6c();

void FUN_00056f04(int param_1)
{
  int iVar1;
  u32 uVar2;
  
  FUN_00056f88();
  if (*(int *)(param_1 + 0x8c) != 0) {
    iVar1 = (*(int *)(*(int *)(param_1 + 0x8c) + 8) != 0)
               ? FUN_0002fe08(*(int *)(*(int *)(param_1 + 0x8c) + 8))
               : 0;
    uVar2 = FUN_00010184(0x10,iVar1 << 6);
    *(u32 *)(param_1 + 0x160) = uVar2;
    uVar2 = FUN_00010184(0x10,iVar1 << 6);
    *(u32 *)(param_1 + 0x164) = uVar2;
    FUN_00057d6c(param_1);
  }
  FUN_000578c0(param_1);
}
