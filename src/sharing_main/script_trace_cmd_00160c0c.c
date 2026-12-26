/* HSTMATCH module=hstp_trans_main.prx start=0x00160c0c end=0x00160c98 symbol=FUN_00160c0c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u8 DAT_003e9630;
extern char DAT_00383e24[];
extern char DAT_00383e3c[];
extern char DAT_00383928[];
extern void FUN_00158b2c(void *);
extern void FUN_0015bb68(const char *, int, int, const char *);
extern void FUN_002990b0(void *, int, int);

typedef struct ScriptTraceCmd {
  int pad0;
  int pad4;
  int arg0;
  int arg1;
  u8 flag;
} ScriptTraceCmd;

typedef struct ScriptTraceCtx {
  int pad0;
  int pad4;
  int pad8;
  void *obj;
} ScriptTraceCtx;

int FUN_00160c0c(ScriptTraceCmd *cmd, ScriptTraceCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_00383e24, cmd->arg0, cmd->arg1,
                 cmd->flag != 0 ? DAT_00383e3c : DAT_00383928);
  }
  if (ctx->obj != 0) {
    FUN_002990b0(ctx->obj, cmd->arg0, cmd->arg1);
  }
  return 0;
}
