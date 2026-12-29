/* HSTMATCH module=hstp_trans_main.prx start=0x0012524c end=0x00125340 symbol=FUN_0012524c lang=c99 */
/* Clone of src/eboot/init_indexed_entry_0011a078.c (hstclone.py tag u1r1s) corrected by an AI agent (Codex, gpt-6.3-astra): reset the indexed handle in TrackSlots and marked it active, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/track_slots.h"

extern u32 DAT_003e1f60;
extern u8 FUN_000587ac(int *, float, int, int);
extern void FUN_00059ac0(int *, int, int);
extern void FUN_00059ba8(int *, float, int);
extern void FUN_00059c1c(int *, float, int);
extern void FUN_00059d68(int *, int);
extern void FUN_00100c80();

/* Resets the handle of one slot to its start state and marks the slot active. */
void FUN_0012524c(TrackSlots *self,int index)
{
  int **handles = self->handles;
  int **slot = &handles[index];
  FUN_000587ac(*slot,0.0f,0,0);
  FUN_00059c1c(*slot,0.0f,-1);
  FUN_00059ba8(*slot,1.0f,-1);
  FUN_00059ac0(*slot,0,-1);
  FUN_00059d68(*slot,-1);
  self->active[index] = 1;
  switch (index) {
  case 9:
  case 1:
  case 5:
  case 0x11:
  case 0xb:
    self->unk44 = 1;
    FUN_00100c80(DAT_003e1f60);
    break;
  default:
    break;
  }
}
