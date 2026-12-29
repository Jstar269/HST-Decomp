/* HSTMATCH module=hstp_trans_main.prx start=0x00161c98 end=0x00161d04 symbol=FUN_00161c98 lang=c99 */
/* Clone of src/eboot/update_value_001557c8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The work is in the if body; false is returned after it. */
#include "hst/types.h"

/* Register reference used by this command: the register number sits at 0x08. */
typedef struct RegRef {
  char pad00[8];
  u32 reg;  /* 0x08 */
} RegRef;

typedef struct Cmd {
  char pad00[4];
  RegRef *src;  /* 0x04 */
} Cmd;

extern void *DAT_003f344c;
extern int *FUN_00157e10(u32, u32);
extern int FUN_001db8f8(void *);
extern u32 FUN_001db978(void *);

/* Stores the host's value into the register named by the command, unless the host check fails. */
bool FUN_00161c98(Cmd *cmd,u32 *regs)
{
  u32 value;
  u32 *slot;
  u32 bank;
  
  if (FUN_001db8f8(DAT_003f344c) == 0) {
    bank = *regs;
    value = FUN_001db978(DAT_003f344c);
    slot = (u32 *)FUN_00157e10(bank,cmd->src->reg);
    *slot = value;
    return true;
  }
  return false;
}
