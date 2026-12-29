/* HSTMATCH module=hstp_trans_main.prx start=0x001606a4 end=0x00160718 symbol=FUN_001606a4 lang=c99 data=0x00383d9c */
/* Clone of src/eboot/bump_counter_store_0015435c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: flag global is unsigned char (lbu), global base typed as a struct pointer, counter+1 computed into a local before the lookup call; readability pass; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x383d9c-0x002dc8c4) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/script_cmd.h"

typedef struct GetRoomNoCmd {
  char pad00[8];
  int reg; /* 0x08 script register that receives the result */
} GetRoomNoCmd;

typedef struct RoomOwner {
  char padd0[0xd0];
  int unkd0; /* 0xd0 the command stores this value plus one */
} RoomOwner;

extern unsigned char DAT_003e9630; /* script trace flag */
extern RoomOwner *DAT_003f344c;
extern int *FUN_00157e10(int, int);
extern void FUN_00158b2c(ScriptCtx *);
extern void FUN_0015bb68(char *, int);

/* Script command "GetRoomNo": store a counter of the owner object plus one in a register. */
int FUN_001606a4(GetRoomNoCmd *cmd, ScriptCtx *ctx)
{
  int value;
  int *slot;
  if (DAT_003e9630 != 0) {
    FUN_00158b2c(ctx);
    FUN_0015bb68("GetRoomNo [%d]\n", cmd->reg);
  }
  value = DAT_003f344c->unkd0 + 1;
  slot = FUN_00157e10(ctx->regs, cmd->reg);
  *slot = value;
  return 0;
}
