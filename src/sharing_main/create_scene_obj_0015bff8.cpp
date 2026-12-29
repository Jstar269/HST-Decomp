/* HSTMATCH module=hstp_trans_main.prx start=0x0015bff8 end=0x0015c0f0 symbol=FUN_0015bff8 lang=c++ data=0x0038387c */
/* Reconstruction by an AI agent from the disassembly (same code as the EBOOT sibling src/eboot/create_scene_obj_0014ffc0.cpp with this module's addresses substituted); corrected by an AI agent (Claude Code, claude-opus-5-6): the two task classes have constructors and a virtual destructor, and the object is made and deleted by them; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

extern "C" {
extern unsigned char DAT_003e9630; /* script trace flag */
extern unsigned char DAT_003e9734; /* script commands suppressed */
extern void *DAT_003f344c;
void FUN_00158b2c(ScriptCtx *);
void FUN_0015bb68(const char *, int);
void FUN_001da430(void *, ScriptActor *, int, int);
}

/* Task that a script command starts. */
class C_001583b4 {
public:
    virtual ~C_001583b4() {}
    virtual int run(float time, ScriptCtx *ctx);
};

class C_0015c0f0 : public C_001583b4 {
public:
    C_0015c0f0() {}
    virtual ~C_0015c0f0() {}
    virtual int run(float time, ScriptCtx *ctx);
};

/* Script command "TextOut": show a text, then create and start a task object for it. Returns the task when it
   keeps running, 0 when it finished immediately or the commands are suppressed. */
extern "C" C_0015c0f0 *FUN_0015bff8(ScriptCmd *cmd, float time, ScriptCtx *ctx)
{
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(ctx);
        FUN_0015bb68("TextOut [%s]\n", cmd->arg0);
    }
    if (DAT_003e9734 != 0) {
        return 0;
    }
    FUN_001da430(DAT_003f344c, ctx->actor, cmd->arg0, -1);

    C_0015c0f0 *task = new C_0015c0f0;
    if (task->run(time, ctx) != 0) {
        if (task != 0) {
            delete task;
        }
        return 0;
    }
    return task;
}
