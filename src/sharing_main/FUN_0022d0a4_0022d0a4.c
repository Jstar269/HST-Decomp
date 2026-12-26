/* HSTMATCH module=hstp_trans_main.prx start=0x0022d0a4 end=0x0022d130 symbol=FUN_0022d0a4 lang=c99 */
/* Clone of src/eboot/FUN_0021db30_0021db30.c (hstclone.py tag u4r4s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: typed the float zero argument and placed the receiver first in the helper prototype; exact match verified; names and types await human review. */
#include "hst/types.h"

extern void FUN_0022d130();
extern void FUN_0022d288();
extern void FUN_0022d4e0();
extern void FUN_0022d604(float param_1,int param_2);
extern void FUN_0022d6c0();
extern void FUN_0022d780(float param_1,int param_2);
extern void FUN_0022d7d0(int param_1,float param_2,float param_3);
extern void FUN_0022da40();

void FUN_0022d0a4(int param_1)
{
  *(u32 *)(param_1 + 0x1e8) = 0xffffffff;
  *(u32 *)(param_1 + 0x1ec) = 0;
  FUN_0022d4e0(param_1,0);
  FUN_0022d604(0.0f,param_1);
  FUN_0022d780(1.0f,param_1);
  FUN_0022da40(param_1,0,0);
  FUN_0022d7d0(param_1,0.0f,0.0f);
  FUN_0022d6c0(param_1,0);
  FUN_0022d130(param_1);
  FUN_0022d288(param_1);
}
