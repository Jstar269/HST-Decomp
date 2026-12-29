/* HSTMATCH module=hstp_trans_main.prx start=0x000f975c end=0x000f97f4 symbol=FUN_000f975c lang=c++ */
/* Clone of src/eboot/init_pair_slots_000f4068.cpp (hstclone.py tag c20s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane is the shared main pane, and its slots are indexed; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: declaration order reversed (iVar6 first), pointer inits in reverse order, uVar2 loaded before iVar1 in the last two blocks; exact match verified; names and types await human review. */
#include "hst/hud_manager.h"

static inline void SetFrame(PaneItem *item, int frame)
{
  item->unk24 = frame;
  item->unk28 = frame;
}

/* Two sides: darkens the two colour words and gives the point digits and their shadows their frames. */
extern "C" void FUN_000f975c(HudMainPane *self)
{
  for (int i = 0; i < 2; i++) {
    *self->color140[i] = 0x33000000;
    *self->color148[i] = 0x33000000;
    SetFrame(self->point[i].digit[0], self->pointFrame[i][0]);
    SetFrame(self->point[i].digit[1], self->pointFrame[i][1]);
    SetFrame(self->point[i].shadow[0], self->point[i].digit[0]->unk24);
    SetFrame(self->point[i].shadow[1], self->point[i].digit[1]->unk24);
  }
  self->unk1c4 = 20;
  self->unk1c8 = 1.0f;
}
