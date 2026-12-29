/* HSTMATCH module=EBOOT.BIN start=0x0006b9c8 end=0x0006b9e8 symbol=FUN_0006b9c8 lang=c99 */
/* Clone of src/sharing_main/FUN_0006cfb0.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): initialize the tree header and root link; exact match verified; names and types await human review. */
#include "hst/table_reader.h"

#include "hst/types.h"

TreeHeader *FUN_0006b9c8(TreeHeader *self,u8 *param_2)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->flag = *param_2;
  self->root = &self->unk04;
  return self;
}
