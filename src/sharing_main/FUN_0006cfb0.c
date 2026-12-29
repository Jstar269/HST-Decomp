/* HSTMATCH module=hstp_trans_main.prx start=0x0006cfb0 end=0x0006cfd0 symbol=FUN_0006cfb0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): initialize the tree header and root link; exact match verified; names and types await human review. */
#include "hst/table_reader.h"

#include "hst/types.h"

TreeHeader *FUN_0006cfb0(TreeHeader *self,u8 *param_2)
{
  self->unk00 = 0;
  self->unk04 = 0;
  self->flag = *param_2;
  self->root = &self->unk04;
  return self;
}
