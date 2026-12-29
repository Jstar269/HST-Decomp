/* HSTMATCH module=hstp_trans_main.prx start=0x0015caec end=0x0015cba4 symbol=FUN_0015caec lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): read quest arguments and clear the manager flag; exact match verified; names and types await human review. */
#include "hst/game.h"

#include "hst/types.h"

extern QuestManager *DAT_003f344c;
extern int FUN_00157e10();
extern void FUN_001daeb8();
extern int FUN_001db8a4();
extern int FUN_001db960();

u32 FUN_0015caec(QuestAction *self,u32 *param_2)
{
  int iVar1;
  u32 uVar2;
  int uVar3;
  u32 *puVar4;
  u32 *puVar5;

  iVar1 = FUN_001db8a4(DAT_003f344c);
  if (iVar1 == 0) {
    uVar2 = *param_2;
    uVar3 = (unsigned char)FUN_001db960(DAT_003f344c);
    puVar4 = (u32 *)FUN_00157e10(uVar2,self->args->unk10);
    *puVar4 = uVar3;
    FUN_001daeb8(DAT_003f344c,self->args->unk0c);
    iVar1 = FUN_001db960(DAT_003f344c);
    if (iVar1 == 0) {
      puVar5 = (u32 *)FUN_00157e10(uVar2,0xb);
      *puVar5 = 0;
    }
    DAT_003f344c->unkfd = 0;
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
