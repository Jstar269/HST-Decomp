/* HSTMATCH module=hstp_trans_main.prx start=0x001604f8 end=0x00160550 symbol=FUN_001604f8 lang=c99 data=0x00383d58 */
/* Clone of src/eboot/notify_dispatch_001541b0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: DAT_003e9630 is an unsigned char flag (lbu); readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383d58-0x002dc889) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/script_cmd.h"

typedef struct TargetCameraCmd {
  char pad00[8];
  int point; /* 0x08 */
} TargetCameraCmd;

extern unsigned char DAT_003e9630; /* script trace flag */
extern void *DAT_003f344c;
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern void FUN_001d6284();

/* Script command "Target Camera": trace it and point the camera at the given point. */
u32 FUN_001604f8(TargetCameraCmd *cmd, ScriptCtx *ctx)
{
  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("Target Camera[point:%d]\n", cmd->point);
  }
  FUN_001d6284(DAT_003f344c, cmd->point);
  return 0;
}
