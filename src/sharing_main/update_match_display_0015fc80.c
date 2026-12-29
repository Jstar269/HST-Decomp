/* HSTMATCH module=hstp_trans_main.prx start=0x0015fc80 end=0x0015fd14 symbol=FUN_0015fc80 lang=c99 */
/* Clone of src/eboot/update_match_display_00153a18.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The work is done in the arm for status 0. */
#include "hst/types.h"
#include "hst/script_cmd.h"

/* Node whose command record sits at 4. */
typedef struct CmdNode {
  char pad00[4];
  ScriptCmd *cmd;    /* 0x04 */
} CmdNode;

extern void *DAT_003f344c;
extern char DAT_00383cb0[];
extern void FUN_000143b0(char *, const char *, u32);
extern u32 *FUN_00157e10(u32, u32);
extern void FUN_001daeb8(void *, void *);
extern int FUN_001db8a4(void *);
extern u32 FUN_001db960(void *);

/* If the host is ready: store its result byte into the command's register and show the name (arg0). */
bool FUN_0015fc80(CmdNode *node,ScriptCtx *ctx)
{
  u32 result;
  u32 *slot;
  u32 regs;
  char name [32];
  
  if (FUN_001db8a4(DAT_003f344c) == 0) {
    regs = ctx->regs;
    result = FUN_001db960(DAT_003f344c) & 0xff;
    slot = (u32 *)FUN_00157e10(regs,node->cmd->arg1);
    *slot = result;
    FUN_000143b0(name,DAT_00383cb0,node->cmd->arg0);
    FUN_001daeb8(DAT_003f344c,name);
    return true;
  }
  return false;
}
