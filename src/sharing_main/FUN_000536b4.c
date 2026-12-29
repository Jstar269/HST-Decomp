/* HSTMATCH module=hstp_trans_main.prx start=0x000536b4 end=0x000537c8 symbol=FUN_000536b4 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): advance a word pointer through the command buffer; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern u8 DAT_002cc260;
extern u32 DAT_003d44bc;
extern u32 * FUN_0003697c();
extern u32 * FUN_00036cd0();
extern u32 * FUN_00037324();
extern u32 * FUN_00053504();
extern u32 * FUN_00053588();

void FUN_000536b4(CommandWriter *self,u32 param_2,u32 param_3,u32 param_4, u32 param_5,u32 param_6,u32 param_7)
{
  u32 *next;
  u32 *out;
  u32 *cmd;

  next = FUN_00036cd0(self->cursor,DAT_003d44bc);
  self->cursor = next;
  out = FUN_00037324(next,DAT_003d44bc);
  self->cursor = out;
  *out = 0x17000000;
  cmd = self->cursor;
  self->cursor = cmd + 1;
  cmd[1] = self->unk04 < 0 ^ 1 | 0x1e000000;
  cmd = self->cursor;
  self->cursor = cmd + 1;
  cmd[1] = 0xc0000301;
  cmd = self->cursor + 1;
  self->cursor = cmd;
  next = FUN_00053588(cmd,&DAT_002cc260);
  self->cursor = next;
  next = FUN_00053504(next,param_2);
  self->cursor = next;
  next = FUN_0003697c(next,param_3,param_4,param_5,0,param_7);
  self->cursor = next;
}
