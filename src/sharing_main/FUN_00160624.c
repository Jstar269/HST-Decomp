/* HSTMATCH module=hstp_trans_main.prx start=0x00160624 end=0x001606a4 symbol=FUN_00160624 lang=c99 data=0x00383d88 */
/* Clone of src/eboot/FUN_001542dc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1v0) corrected by an AI agent: DAT_003e9630 is unsigned char (lbu), the ctx->regs load is hoisted into a local before the value test, and the value is selected with if (x != 0) val else 0 so the branch stays non-likely; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383d88-0x002dc8b2) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/script_cmd.h"

typedef struct GetPcNumberCmd {
  char pad00[8];
  int reg; /* 0x08 script register that receives the result */
} GetPcNumberCmd;

typedef struct PcObj {
  char pad00[0x1b4];
  u32 number; /* 0x1b4 */
} PcObj;

typedef struct PcOwner {
  char pad00[0x50];
  PcObj *pc; /* 0x50 */
} PcOwner;

extern unsigned char DAT_003e9630; /* script trace flag */
extern PcOwner *DAT_003f3450;
extern u32 *FUN_00157e10(u32 regs, int reg);
extern void FUN_00158b2c(ScriptCtx *ctx);
extern void FUN_0015bb68(const char *fmt, int b);

/* Script command "GetPcNumber": store the number of the current PC (0 when there is none) in a register. */
u32 FUN_00160624(GetPcNumberCmd *cmd, ScriptCtx *ctx)
{
  u32 *slot;
  u32 number;

  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("GetPcNumber [%d]\n", cmd->reg);
  }
  u32 regs = ctx->regs;
  if (DAT_003f3450->pc != 0) {
    number = DAT_003f3450->pc->number;
  }
  else {
    number = 0;
  }
  slot = FUN_00157e10(regs, cmd->reg);
  *slot = number;
  return 0;
}
