/* HSTMATCH module=hstp_trans_main.prx start=0x0015c744 end=0x0015c840 symbol=FUN_0015c744 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the task is a class with its constructor and virtual functions, and the progress is the second parameter; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

extern "C" {
extern unsigned char DAT_003e9630; /* script trace flag */
extern unsigned char DAT_003e9734; /* when set the command creates nothing */
extern int DAT_003f344c;
extern char DAT_003838e0[];   /* "EventText [%d, %s]\n" */
extern void FUN_00158b2c(ScriptCtx *); /* indents the trace line */
extern void FUN_0015bb68(const char *, int, int);
extern void FUN_001da640(int, ScriptActor *, int, int);
}

/* The task of this command. */
struct EventTextTask : ScriptTask {
  EventTextTask() {}
  virtual ~EventTextTask();
  virtual int Run(float progress, ScriptCtx *ctx);
};

/* Script command "EventText": creates the event-text task and runs it; returns the task, or 0 when it finished at once. */
extern "C" ScriptTask *FUN_0015c744(ScriptCmd *cmd, float progress, ScriptCtx *ctx)
{
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68(DAT_003838e0, cmd->arg1, cmd->arg0);
  }
  if (DAT_003e9734 != 0) {
    return 0;
  }
  FUN_001da640(DAT_003f344c, ctx->actor, cmd->arg1, cmd->arg0);
  ScriptTask *task = new EventTextTask;
  if (task->Run(progress, ctx) != 0) {
    SafeDelete(task);
    return 0;
  }
  return task;
}
