/* HSTMATCH module=hstp_trans_main.prx start=0x0015e970 end=0x0015e9e0 symbol=FUN_0015e970 lang=c99 data=0x00383b74 */
/* Clone of src/eboot/two_stage_notify_001527e8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: DAT_003e9630 is an unsigned char flag (lbu), not undefined4; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383b74-0x002dc69c) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/script_cmd.h"

extern unsigned char DAT_003e9630; /* script trace flag */
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern void FUN_00299000();

/* Script command "SePlay": arg1 is the sound name (a string) and arg0 an integer; both go to the actor's sound call,
   which is skipped when the actor is missing. */
u32 FUN_0015e970(ScriptCmd *cmd,ScriptCtx *ctx)
{
  if (ctx->actor != 0) {
    FUN_00299000(ctx->actor,cmd->arg1,cmd->arg0
                );
  }
  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("SePlay [%s:%d]\n",cmd->arg1,
                 cmd->arg0);
  }
  return 0;
}
