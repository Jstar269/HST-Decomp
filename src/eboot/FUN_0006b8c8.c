/* HSTMATCH module=EBOOT.BIN start=0x0006b8c8 end=0x0006b96c symbol=FUN_0006b8c8 lang=c99 */
/* Clone of src/sharing_main/FUN_0006ceb0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the found tree node and insertion result; exact match verified; names and types await human review. */
#include "hst/table_reader.h"

#include "hst/types.h"

extern u8 DAT_002d12bc;
extern u8 DAT_002d12bd;
extern u32 * FUN_0006bfe8();
extern u32 * FUN_0006c744();

void FUN_0006b8c8(InsertResult *result,u32 param_2,int *param_3)
{
  u32 uVar1;
  KeyNode *node;
  u8 local_1;
  u8 local_2;
  KeyNode *found;

  uVar1 = (unsigned int)(FUN_0006bfe8(param_2,param_3,&found,&local_1,&local_2));
  if ((found == 0) || (found->key < *param_3)) {
    node = (KeyNode *)(FUN_0006c744(param_2,uVar1,local_1,local_2,param_3));
    result->node = node;
    result->inserted = DAT_002d12bc;
  }
  else {
    result->node = found;
    result->inserted = DAT_002d12bd;
  }
}
