/* HSTMATCH module=hstp_trans_main.prx start=0x0015c3f4 end=0x0015c490 symbol=FUN_0015c3f4 lang=c99 data=0x003838a8 */
/* Clone of src/eboot/store_masked_result_001503bc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: flag global typed unsigned char (lbu), the call result masked with 0xff before the store, uVar4/uVar5 declaration order swapped for the s-registers; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x3838a8-0x002dc3df) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/script_cmd.h"

extern u8 DAT_003e9630; /* script trace flag */
extern u32 DAT_003f344c;
extern u32 * FUN_00157e10(); /* register slot of a script register bank */
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern int FUN_001db920();

/* Script command "IsExistText": ask the host whether the text exists and store the 0/1 answer in a register. */
u32 FUN_0015c3f4(ScriptCmd *cmd,ScriptCtx *ctx)
{
  u32 *trace_reg;
  u32 found;
  u32 *slot;
  u32 regs;
  u32 actor;
  
  actor = (u32)ctx->actor;
  regs = ctx->regs;
  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    trace_reg = FUN_00157e10(regs,8);
    FUN_0015bb68("IsExistText [%s_%02d, reg:%d]\n",cmd->arg0,*trace_reg,
                 cmd->arg1);
  }
  found = FUN_001db920(DAT_003f344c,actor,cmd->arg0) & 0xff;
  slot = FUN_00157e10(regs,cmd->arg1);
  *slot = found;
  return 0;
}
