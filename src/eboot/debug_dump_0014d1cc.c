/* HSTMATCH module=EBOOT.BIN start=0x0014d1cc end=0x0014d25c symbol=FUN_0014d1cc lang=c99 helpers=FUN_0014c610@0x0014c610-0x0014c63c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the indent trace that the function repeats is the inlined body of the same file's FUN_0014d044; the empty log stub FUN_0014c610 is a same-file static placed by helpers=; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"
#include "hst/script_node.h"

extern unsigned char DAT_003402f0;
extern char DAT_002dc240[];
extern char DAT_002dc24c[];
extern char DAT_002dc250[];
extern char DAT_002dc254[];

static void FUN_0014c610(...)
{
}

/* Debug log: prints a header line and one indent marker per nesting level (when logging is on); FUN_0014d044 is its
   copy outside this function. */
static inline void TraceIndent(ScriptRunCtx *ctx)
{
    int i;
    if (DAT_003402f0 != 0) {
        FUN_0014c610(DAT_002dc240);
        for (i = 0; i < ctx->depth + 1; i++) {
            FUN_0014c610(DAT_002dc24c);
        }
    }
}

int FUN_0014d1cc(ScriptCmd *cmd, ScriptRunCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        TraceIndent(ctx);
        FUN_0014c610(DAT_002dc250);
    }
    FUN_0014c610(cmd->arg0);
    FUN_0014c610(DAT_002dc254);
    return 0;
}
