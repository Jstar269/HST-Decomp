/* HSTMATCH module=hstp_trans_main.prx start=0x0006ceb0 end=0x0006cf54 symbol=FUN_0006ceb0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): type the found tree node and insertion result; exact match verified; names and types await human review. */
#include "hst/table_reader.h"

#include "hst/types.h"

extern u8 DAT_003772d0;
extern u8 DAT_003772d1;
extern u32 * FUN_0006d5d0();
extern u32 * FUN_0006dd2c();

void FUN_0006ceb0(InsertResult *result,u32 param_2,int *param_3)
{
  u32 uVar1;
  KeyNode *node;
  u8 local_1;
  u8 local_2;
  KeyNode *found;

  uVar1 = (unsigned int)(FUN_0006d5d0(param_2,param_3,&found,&local_1,&local_2));
  if ((found == 0) || (found->key < *param_3)) {
    node = (KeyNode *)(FUN_0006dd2c(param_2,uVar1,local_1,local_2,param_3));
    result->node = node;
    result->inserted = DAT_003772d0;
  }
  else {
    result->node = found;
    result->inserted = DAT_003772d1;
  }
}
