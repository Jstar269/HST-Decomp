/* HSTMATCH module=hstp_trans_main.prx start=0x0022a100 end=0x0022a154 symbol=FUN_0022a100 lang=c99 rodata=0x002d9e80 */
/* Clone of src/eboot/FUN_0021ab8c_0021ab8c.c (hstclone.py tag ds1011s2): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a2/v0r) corrected by an AI agent: indexed the table as base[index + 0x3b] to emit the retail index-first address addition; exact match verified; names and types await human review. */
#include "hst/types.h"

u32 FUN_0022a100(int *param_1)
{
  bool bVar1;
  u32 uVar2;
  u32 *base;
  int index;
  
  bVar1 = false;
  switch(param_1[1]) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 8:
  case 9:
  case 10:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    bVar1 = true;
  }
  if (bVar1) {
    base = (u32 *)*param_1;
    index = *(int *)((char *)base + 0xe8);
    uVar2 = base[index + 0x3b];
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}
