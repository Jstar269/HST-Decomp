/* HSTMATCH module=hstp_trans_main.prx start=0x0015ede8 end=0x0015ee74 symbol=FUN_0015ede8 lang=c99 data=0x00383bc0 */
/* Reconstruction by an AI agent from the disassembly (adapted from the EBOOT twin src/eboot/log_object_entry_00152c60.c, Sharing addresses substituted: DAT_003e9630 log flag, FUN_00158b2c, FUN_0015bb68 print, FUN_00157ec0); corrected by an AI agent (Claude Code, claude-opus-5-6): the text of the EBOOT half with its shared types; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

extern unsigned char DAT_003e9630; /* script trace flag */
extern char DAT_00383a64;
extern char DAT_00383a68;
extern void FUN_00157ec0(int, int, unsigned char);
extern void FUN_00158b2c(void *);
extern void FUN_0015bb68(char *, int, char *);

/* Script command "SetActiveArea": arg0 is the area number, the low byte of arg1 its on/off state (passed on inverted). */
int FUN_0015ede8(ScriptCmd *cmd, ScriptCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68("SetActiveArea[%d:%s]\n", cmd->arg0,
                 *(unsigned char *)&cmd->arg1 != 0 ? &DAT_00383a64 : &DAT_00383a68);
  }
  FUN_00157ec0(ctx->regs, cmd->arg0, (*(unsigned char *)&cmd->arg1 != 0) ^ 1);
  return 0;
}
