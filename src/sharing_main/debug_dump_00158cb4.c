/* HSTMATCH module=hstp_trans_main.prx start=0x00158cb4 end=0x00158d44 symbol=FUN_00158cb4 lang=c99 helpers=FUN_00157280@0x00157280-0x001572ac */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the indent trace that the function repeats is the inlined body of the same file's FUN_00158b2c; the empty log stub FUN_00157280 is a same-file static placed by helpers=; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"
#include "hst/script_node.h"

extern unsigned char DAT_003e9630;
extern char DAT_003836b8[];
extern char DAT_003836c4[];
extern char DAT_003836c8[];
extern char DAT_003836cc[];

static void FUN_00157280(...)
{
}

/* Debug log: prints a header line and one indent marker per nesting level (when logging is on); FUN_00158b2c is its
   copy outside this function. */
static inline void TraceIndent(ScriptRunCtx *ctx)
{
    int i;
    if (DAT_003e9630 != 0) {
        FUN_00157280(DAT_003836b8);
        for (i = 0; i < ctx->depth + 1; i++) {
            FUN_00157280(DAT_003836c4);
        }
    }
}

int FUN_00158cb4(ScriptCmd *cmd, ScriptRunCtx *ctx)
{
    if (DAT_003e9630 != 0) {
        TraceIndent(ctx);
        FUN_00157280(DAT_003836c8);
    }
    FUN_00157280(cmd->arg0);
    FUN_00157280(DAT_003836cc);
    return 0;
}
