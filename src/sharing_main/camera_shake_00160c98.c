/* HSTMATCH module=hstp_trans_main.prx start=0x00160c98 end=0x00160d1c symbol=FUN_00160c98 lang=c99 data=0x00383e44 */
/* Clone of src/eboot/camera_shake_001548e0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a3) corrected by an AI agent: typed FUN_00020f84 float->long long, aligned 64-bit arg to even register pair, typed FUN_00299b48 float parameter in f12; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383e44-0x002dc977) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/script_cmd.h"

typedef struct CameraShakeCmd {
  char pad00[8];
  float amount; /* 0x08 */
  int arg1;     /* 0x0c */
  int arg2;     /* 0x10 */
} CameraShakeCmd;

extern unsigned char DAT_003e9630; /* script trace flag */
extern long long FUN_00020f84(float);
extern void FUN_00158b2c(ScriptCtx *);
extern void FUN_0015bb68(const void *, ...);
extern void FUN_00299b48(ScriptActor *, float, int, int);

/* Script command "CameraShake": trace it and shake the camera of the context's actor. */
int FUN_00160c98(CameraShakeCmd *cmd, ScriptCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    long long amount = FUN_00020f84(cmd->amount);
    FUN_0015bb68("CameraShake [%.3f(%d,%d)]\n", amount, cmd->arg1, cmd->arg2);
  }
  ScriptActor *actor = ctx->actor;
  if (actor != 0) {
    FUN_00299b48(actor, cmd->amount, cmd->arg1, cmd->arg2);
  }
  return 0;
}
