/* HSTMATCH module=hstp_trans_main.prx start=0x0015c1f4 end=0x0015c2f0 symbol=FUN_0015c1f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the task is a class with its constructor and virtual functions, and the progress is the second parameter; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

extern "C" {
extern unsigned char DAT_003e9630; /* script trace flag */
extern unsigned char DAT_003e9734; /* when set the command creates nothing */
extern int DAT_003f344c;
extern char DAT_0038388c[];
extern void FUN_00158b2c(ScriptCtx *); /* indents the trace line */
extern void FUN_0015bb68(const char *, int, int);
extern void FUN_001da150(int, ScriptActor *, int, int);
}

/* The task of this command. */
struct SelectTask : ScriptTask {
  SelectTask() {}
  virtual ~SelectTask();
  virtual int Run(float progress, ScriptCtx *ctx);
};

/* Script command "TextOutSelect": creates the text-select task and runs it; returns the task, or 0 when it finished at once. */
extern "C" ScriptTask *FUN_0015c1f4(ScriptCmd *cmd, float progress, ScriptCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_0038388c, cmd->arg0, cmd->arg1);
  }
  if (DAT_003e9734 != 0) {
    return 0;
  }
  FUN_001da150(DAT_003f344c, ctx->actor, cmd->arg0, cmd->arg1);
  ScriptTask *task = new SelectTask;
  if (task->Run(progress, ctx) != 0) {
    SafeDelete(task);
    return 0;
  }
  return task;
}
