/* HSTMATCH module=hstp_trans_main.prx start=0x00159024 end=0x00159158 symbol=FUN_00159024 lang=c++ helpers=FUN_00157280@0x00157280-0x001572ac bss=0x003e9634 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p7, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Copies a script data command's arguments into the global int register table (starting at slot 8) with bounds check, then constructs the 0x28-byte command object. */
#include "hst/script_node.h"

typedef struct DataCmd {
    ScriptNode base;
    int id;         /* 0x08 */
    unsigned count; /* 0x0c */
    int data[1];    /* 0x10 */
} DataCmd;

extern "C" {
static void FUN_00157280(...) {}
}
extern unsigned char DAT_003e9630;
extern char DAT_003836b8[];
extern char DAT_003836c4[];
extern char DAT_003836e8[];
extern const char DAT_003834cc[];
extern const char DAT_003835d0[];
extern const char DAT_0038350c[];

static inline int &TableInt(int index)
{
    static int table[32];
    if (!(index >= 0 && index < 32)) {
        FUN_00157280(DAT_003834cc, DAT_003835d0, DAT_0038350c, 375);
        for (;;) {}
    }
    return table[index];
}

extern "C" {
void *FUN_00000bcc(int);
void *FUN_00159158(void *, ScriptVars *, int, int);

void *FUN_00159024(DataCmd *cmd, ScriptRunCtx *ctx)
{
    int id;
    ScriptVars *vars;
    void *obj;

    if (DAT_003e9630 != 0) {
        switch (DAT_003e9630) {
        case 0:
            id = cmd->id;
            break;
        default:
            FUN_00157280(DAT_003836b8);
            for (int n = 0; n < ctx->depth + 1; n++)
                FUN_00157280(DAT_003836c4);
            id = cmd->id;
            break;
        }
        FUN_00157280(DAT_003836e8, id);
    }
    vars = ctx->vars;
    for (int k = 0; k < cmd->count; k++)
        TableInt(k + 8) = cmd->data[k];
    obj = FUN_00000bcc(0x28);
    if (obj != 0)
        obj = FUN_00159158(obj, vars, cmd->id, ctx->unk0c);
    return obj;
}
}
