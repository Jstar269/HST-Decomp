/* HSTMATCH module=hstp_trans_main.prx start=0x002b0194 end=0x002b0200 symbol=FUN_002b0194 lang=c99 */
/* Clone of src/eboot/FUN_002a0d88_002a0d88.c (hstclone.py tag u4r4s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a7) corrected by an AI agent: kept the update flag as int and narrowed it after the float stores; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_00113a50();

void FUN_002b0194(float param_1,float param_2,int param_3,int param_4)
{
  int bVar1;
  bool bVar2;
  
  bVar1 = param_4 != 0;
  if ((!bVar1) && (bVar1 = true, *(float *)(param_3 + 0x108) == param_1)) {
    bVar1 = false;
  }
  if (!(bVar1)) {
    bVar1 = *(float *)(param_3 + 0x10c) != param_2;
  }
  *(float *)(param_3 + 0x108) = param_1;
  *(float *)(param_3 + 0x10c) = param_2;
  bVar2 = (bool)bVar1;
  if (bVar2) {
    FUN_00113a50();
  }
}
