/* HSTMATCH module=EBOOT.BIN start=0x001528d8 end=0x00152948 symbol=FUN_001528d8 lang=c99 data=0x002dc69c */
/* Clone of src/eboot/two_stage_notify_001527e8.c (hstclone.py tag c46) corrected by an AI agent (Codex, gpt-6.3-astra): passed the script actor and SeStop arguments to the sound and trace calls; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

extern unsigned char DAT_003402f0;
extern void FUN_0014d044();
extern void FUN_0014fd94();
extern void FUN_00287924();

u32 FUN_001528d8(ScriptCmd *cmd, ScriptCtx *ctx)
{
  if (ctx->actor != 0) {
    FUN_00287924(ctx->actor, cmd->arg1, cmd->arg0);
  }
  if (DAT_003402f0 != '\0') {
    FUN_0014d044(ctx);
    FUN_0014fd94("SeStop [%s]\n", cmd->arg1, cmd->arg0);
  }
  return 0;
}
