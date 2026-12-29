/* HSTMATCH module=hstp_trans_main.prx start=0x0015c658 end=0x0015c6c4 symbol=FUN_0015c658 lang=c99 */
/* Clone of src/eboot/write_byte_from_mode_00150620.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (external matching lane); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/script_cmd.h"

extern u32 DAT_003f344c;
extern int FUN_00157e10(); /* register slot of a script register bank */
extern int FUN_001db8b8();
extern u8 FUN_001db96c();

/* Script command: when the host query FUN_001db8b8 returns 0, store the host byte value in the command source register and return 1. */
bool FUN_0015c658(ScriptCmd *cmd,ScriptCtx *ctx)
{
  u32 regs;

  if (FUN_001db8b8(DAT_003f344c) == 0) {
    regs = ctx->regs;
    *(u32 *)FUN_00157e10(regs,cmd->src->reg) =
         FUN_001db96c(DAT_003f344c) & 0xff;
    return 1;
  }
  return 0;
}
