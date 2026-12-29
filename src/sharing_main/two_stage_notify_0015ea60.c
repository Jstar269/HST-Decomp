/* HSTMATCH module=hstp_trans_main.prx start=0x0015ea60 end=0x0015ead0 symbol=FUN_0015ea60 lang=c99 data=0x00383b84 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the same text as its twin src/eboot/two_stage_notify_001528d8.c; exact match verified; names and types await human review. Data: its string literal is defined in place and placed with data=. */
#include "hst/script_cmd.h"

extern unsigned char DAT_003e9630;
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern void FUN_00299058();

u32 FUN_0015ea60(ScriptCmd *cmd, ScriptCtx *ctx)
{
  if (ctx->actor != 0) {
    FUN_00299058(ctx->actor, cmd->arg1, cmd->arg0);
  }
  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("SeStop [%s]\n", cmd->arg1, cmd->arg0);
  }
  return 0;
}
