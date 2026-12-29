/* HSTMATCH module=EBOOT.BIN start=0x00052bf4 end=0x00052d08 symbol=FUN_00052bf4 lang=c99 */
/* Clone of src/sharing_main/FUN_000536b4.c (hstclone.py tag c20r): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): advance a word pointer through the command buffer; exact match verified; names and types await human review. */
#include "hst/actor_state.h"

#include "hst/types.h"

extern u8 DAT_002bc410;
extern u32 DAT_0032b17c;
extern u32 * FUN_00036954();
extern u32 * FUN_00036ca8();
extern u32 * FUN_000372fc();
extern u32 * FUN_00052a44();
extern u32 * FUN_00052ac8();

void FUN_00052bf4(CommandWriter *self,u32 param_2,u32 param_3,u32 param_4, u32 param_5,u32 param_6,u32 param_7)
{
  u32 *next;
  u32 *out;
  u32 *cmd;

  next = FUN_00036ca8(self->cursor,DAT_0032b17c);
  self->cursor = next;
  out = FUN_000372fc(next,DAT_0032b17c);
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
  next = FUN_00052ac8(cmd,&DAT_002bc410);
  self->cursor = next;
  next = FUN_00052a44(next,param_2);
  self->cursor = next;
  next = FUN_00036954(next,param_3,param_4,param_5,0,param_7);
  self->cursor = next;
}
