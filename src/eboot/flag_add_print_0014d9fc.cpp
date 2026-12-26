/* HSTMATCH module=EBOOT.BIN start=0x0014d9fc end=0x0014dc3c symbol=FUN_0014d9fc lang=c++ rodata=0x002c19d8 helpers=FUN_0014c610@0x0014c610-0x0014c63c */
/* Reconstruction by an AI agent: port of flag_set_print_0014d7fc.cpp from the same module, addresses taken from the disassembly (lane agy1224s6, Claude Opus 5.6); exact match verified; the log stub FUN_0014c610 is a same-file static helper placed by helpers=; names and types await human review. */
#include "hst/script_node.h"
extern "C" {
extern int *FUN_0022a940(int);
extern float *FUN_0022a958(int);
extern int *FUN_0022a970(int);
extern float *FUN_0022a98c(int);
extern unsigned char DAT_003402f0;
extern int DAT_003402f4[];
extern float DAT_00340374[];
extern char *DAT_002c19c0[];
extern char DAT_002dc240[];
extern char DAT_002dc24c[];
extern char DAT_002dc2ec[];
extern char DAT_002dc300[];
}
extern "C" {
static void FUN_0014c610(...) {}
}

static inline int *IntVar(ScriptVars *vars, int index) { return &vars->ints[index]; }
static inline float *FloatVar(ScriptVars *vars, int index) { return &vars->floats[index]; }

static inline void LogIndent(ScriptRunCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014c610(DAT_002dc240);
        for (int i = 0; i < ctx->depth + 1; i++) {
            FUN_0014c610(DAT_002dc24c);
        }
    }
}

/* Logs the command when debug output is on, then adds its value to the variable it names. */
extern "C" int FUN_0014d9fc(VarCmd *cmd, ScriptRunCtx *ctx)
{
    int type;
    int *ip;
    float *fp;
    ScriptVars *vars;

    if (DAT_003402f0 != 0) {
        LogIndent(ctx);
        type = cmd->type;
        switch (type) {
        case VAR_KIND_FLOAT_A:
        case VAR_KIND_FLOAT_B:
        case VAR_KIND_LOCAL_FLOAT:
            FUN_0014c610(DAT_002dc2ec, DAT_002c19c0[type], cmd->value.f);
            break;
        default:
            FUN_0014c610(DAT_002dc300, DAT_002c19c0[type], cmd->value.i);
            break;
        }
    }
    type = cmd->type;
    vars = ctx->vars;
    switch (type) {
    case VAR_KIND_INT_A:
        ip = FUN_0022a940(cmd->index);
        *ip += cmd->value.i;
        break;
    case VAR_KIND_FLOAT_A:
        fp = FUN_0022a958(cmd->index);
        *fp += cmd->value.f;
        break;
    case VAR_KIND_INT_B:
        ip = FUN_0022a970(cmd->index);
        *ip += cmd->value.i;
        break;
    case VAR_KIND_FLOAT_B:
        fp = FUN_0022a98c(cmd->index);
        *fp += cmd->value.f;
        break;
    case VAR_KIND_LOCAL_INT:
        *IntVar(vars, cmd->index) += cmd->value.i;
        break;
    case VAR_KIND_LOCAL_FLOAT:
        *FloatVar(vars, cmd->index) += cmd->value.f;
        break;
    case VAR_KIND_GLOBAL_INT:
        DAT_003402f4[cmd->index] += cmd->value.i;
        break;
    case VAR_KIND_GLOBAL_FLOAT:
        DAT_00340374[cmd->index] += cmd->value.f;
        break;
    }
    return 0;
}
