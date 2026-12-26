/* HSTMATCH module=hstp_trans_main.prx start=0x002131f4 end=0x00213330 symbol=FUN_002131f4 lang=c99 */
/* Clone of src/eboot/FUN_0020498c_0020498c.c (hstclone.py tag u5cr1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a2) corrected by an AI agent: shared the allocation and table store across the null path and used a zeroed four-word local array; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_002cc260;
extern u8 DAT_003f468c;
extern int FUN_00000bcc();
extern u32 * FUN_000934c8(void *);
extern void FUN_00095358();
extern void FUN_00095380();
extern void FUN_000953a8(float param_1,int param_2);

int * FUN_002131f4(int *param_1,int param_2,u8 param_3)
{
  u32 *puVar1;
  int iVar2;
  u32 local_values[4];
  
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  *(u8 *)(param_1 + 2) = param_3;
  *(u8 *)((int)param_1 + 9) = 0;
  param_1[1] = param_2;
  if (*(int *)(&DAT_003f468c + param_2 * 4) == 0) {
    puVar1 = (u32 *)FUN_00000bcc(0xe0);
    if (puVar1 != (u32 *)0x0) {
      puVar1 = FUN_000934c8(puVar1);
    }
    *(u32 **)(&DAT_003f468c + param_1[1] * 4) = puVar1;
  }
  *param_1 = *(int *)(&DAT_003f468c + param_1[1] * 4);
  local_values[0] = 0;
  local_values[1] = 0;
  local_values[2] = 0;
  local_values[3] = 0;
  FUN_00095380(*param_1,local_values);
  FUN_000953a8(1.0f,*param_1);
  FUN_00095358(*param_1,&DAT_002cc260);
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  param_1[0x10] = 0x3f800000;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0x3f800000;
  *(u8 *)(param_1 + 0x1b) = 0;
  *(u8 *)(param_1 + 0x1d) = 0;
  *(u8 *)((int)param_1 + 0x75) = 0;
  *(u8 *)((int)param_1 + 0x76) = 0;
  *(u8 *)((int)param_1 + 0x77) = 0;
  *(u8 *)(param_1 + 0x1e) = 0;
  return param_1;
}
