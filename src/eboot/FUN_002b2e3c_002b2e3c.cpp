/* HSTMATCH module=EBOOT.BIN start=0x002b2e3c end=0x002b2ec8 symbol=FUN_002b2e3c lang=c++ data=0x0030308c */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with NpcList of hst/npc_list.h, one loop over the kinds; exact match verified; names and types await human review. */
#include "hst/npc_list.h"

extern "C" {
extern float DAT_00302e20;
void FUN_00103540(float, LayoutScreen &);
void FUN_001037c8(LayoutScreen &, int);
void FUN_00104118(LayoutScreen &, const char *, int);
}

/* Loads the layout of the NPC list and clears the counts of every kind. */
extern "C" void FUN_002b2e3c(NpcList *self)
{
    FUN_00104118(*self, "data/menu/npc_list/npc_list.lay", 0);
    FUN_001037c8(*self, -2);
    FUN_00103540(DAT_00302e20, *self);
    for (int i = 0; i < NPC_KINDS; i++) {
        self->total[i] = 0;
        self->done[i] = 0;
    }
}
