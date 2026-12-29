/* HSTMATCH module=EBOOT.BIN start=0x001501bc end=0x001502b8 symbol=FUN_001501bc lang=c++ data=0x002dc3a4 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): the task is a ScriptTask made with new and deleted with the shared SafeDelete; exact match verified; names and types await human review. Data: its string literal is defined in place and placed with data= (tools/hstdatapool.py). */
#include "hst/script_cmd.h"

extern "C" {
extern unsigned char DAT_003402f0; /* script trace flag */
extern unsigned char DAT_003403f4; /* when set the command creates nothing */
extern int DAT_0034a114;
void FUN_0014d044(ScriptCtx *); /* indents the trace line */
void FUN_0014fd94(const char *, ...);
void FUN_001cb980(int, ScriptActor *, int, int);
}

/* Waits for the choice that the player makes in a text. */
struct SelectTask : ScriptTask {
    SelectTask() {}
    virtual ~SelectTask();
    virtual int Run(float progress, ScriptCtx *ctx);
};

/* Script command "TextOutSelect": shows the text and runs its task once; returns the task, or 0 when it has finished. */
extern "C" ScriptTask *FUN_001501bc(ScriptCmd *cmd, float progress, ScriptCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94("TextOutSelect [%s, op:%d]\n", cmd->arg0, cmd->arg1);
    }
    if (DAT_003403f4 != 0)
        return 0;
    FUN_001cb980(DAT_0034a114, ctx->actor, cmd->arg0, cmd->arg1);
    ScriptTask *task = new SelectTask;
    if (task->Run(progress, ctx) != 0) {
        SafeDelete(task);
        return 0;
    }
    return task;
}
