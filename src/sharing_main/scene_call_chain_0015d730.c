/* HSTMATCH module=hstp_trans_main.prx start=0x0015d730 end=0x0015d7c4 symbol=FUN_0015d730 lang=c99 data=0x003839f0 */
/* Clone of src/eboot/scene_call_chain_00151688.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag gen-a1/v0) corrected by an AI agent: DAT_003e9630 is unsigned char (lbu), local declaration order value, first, second for the saved-register assignment; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x3839f0-0x002dc522) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/types.h"

/* The actor's check values, read by the check commands. */
typedef struct CheckActor { char pad00[0x34]; u32 unk34; u32 unk38; } CheckActor;
/* Context view whose actor field is a CheckActor. */
typedef struct CheckCtx { u32 regs; u32 unk04; u32 unk08; CheckActor *actor; } CheckCtx;

extern unsigned char DAT_003e9630; /* script trace flag */
extern int FUN_00157e10(); /* register slot of a script register bank */
extern void FUN_00158b2c();
extern void FUN_0015bb68();
extern bool FUN_0023b388();

#define TALK_REG 8 /* register holding the talk value */

/* Script command "CmdCheckTalkProc": log the actor's two check values and the register value when tracing, then
   run the check. */
u32 FUN_0015d730(u32 cmd,CheckCtx *ctx)
{
  u32 value;
  u32 first;
  u32 second;
  u32 *slot;
  
  first = ctx->actor->unk34;
  second = ctx->actor->unk38;
  slot = (u32 *)FUN_00157e10(ctx->regs,TALK_REG);
  value = *slot;
  if (DAT_003e9630 != '\0') {
    FUN_00158b2c(ctx);
    FUN_0015bb68("CmdCheckTalkProc(%d, %d)\n",first,value);
  }
  FUN_0023b388(first,second,value);
  return 0;
}
