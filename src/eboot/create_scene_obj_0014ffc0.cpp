/* HSTMATCH module=EBOOT.BIN start=0x0014ffc0 end=0x001500b8 symbol=FUN_0014ffc0 lang=c++ data=0x002dc394 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): the two task classes have constructors and a virtual destructor, and the object is made and deleted by them; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002dc394-0x002dc3a2) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/script_cmd.h"

extern "C" {
extern unsigned char DAT_003402f0; /* script trace flag */
extern unsigned char DAT_003403f4; /* script commands suppressed */
extern void *DAT_0034a114;
void FUN_0014d044(ScriptCtx *);
void FUN_0014fd94(const char *, int);
void FUN_001cbccc(void *, ScriptActor *, int, int);
}

/* Task that a script command starts. */
class C_001583b4 {
public:
    virtual ~C_001583b4() {}
    virtual int run(float time, ScriptCtx *ctx);
};

class C_001500b8 : public C_001583b4 {
public:
    C_001500b8() {}
    virtual ~C_001500b8() {}
    virtual int run(float time, ScriptCtx *ctx);
};

/* Script command "TextOut": show a text, then create and start a task object for it. Returns the task when it
   keeps running, 0 when it finished immediately or the commands are suppressed. */
extern "C" C_001500b8 *FUN_0014ffc0(ScriptCmd *cmd, float time, ScriptCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94("TextOut [%s]\n", cmd->arg0);
    }
    if (DAT_003403f4 != 0) {
        return 0;
    }
    FUN_001cbccc(DAT_0034a114, ctx->actor, cmd->arg0, -1);

    C_001500b8 *task = new C_001500b8;
    if (task->run(time, ctx) != 0) {
        if (task != 0) {
            delete task;
        }
        return 0;
    }
    return task;
}
