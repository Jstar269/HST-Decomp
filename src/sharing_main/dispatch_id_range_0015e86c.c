/* HSTMATCH module=hstp_trans_main.prx start=0x0015e86c end=0x0015e8f0 symbol=FUN_0015e86c lang=c99 data=0x00383b5c */
/* Clone of src/eboot/dispatch_id_range_001526e4.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: DAT_003e9630 is unsigned char (lbu) and the if/else tests iVar1 >= 10000 first; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383b5c-0x002dc68b) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"
#include "hst/script_cmd.h"

/* Camera numbers from this value upward select the second camera table, relative to it. */
#define CAMERA_SECOND_TABLE 10000

extern unsigned char DAT_003e9630; /* script trace flag */
extern u32 DAT_003f344c;
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern void FUN_001dbb1c();
extern void FUN_001dbb6c();

/* Script command "ChangeCamera": arg0 is the camera number, arg1 the extra argument passed through. */
u32 FUN_0015e86c(ScriptCmd *cmd,ScriptCtx *ctx)
{
  int camera;

  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("ChangeCamera [%d, %d]\n",cmd->arg0,
                 cmd->arg1);
  }
  camera = cmd->arg0;
  if (camera >= CAMERA_SECOND_TABLE) {
    FUN_001dbb1c(DAT_003f344c,camera + -CAMERA_SECOND_TABLE,cmd->arg1);
  }
  else {
    FUN_001dbb6c(DAT_003f344c,camera,cmd->arg1);
  }
  return 0;
}
