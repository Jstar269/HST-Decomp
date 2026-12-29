/* HSTMATCH module=hstp_trans_main.prx start=0x002c28fc end=0x002c2988 symbol=FUN_002c28fc lang=c++ data=0x003ac2d8 */
/* Clone of src/eboot/FUN_002b2e3c_002b2e3c.cpp with the addresses of this module; corrected by an AI agent (Claude Code, claude-opus-5-6): C++ with NpcList of hst/npc_list.h, one loop over the kinds; exact match verified; names and types await human review. */
#include "hst/npc_list.h"

extern "C" {
extern float DAT_003ac028;
void FUN_00108e6c(float, LayoutScreen &);
void FUN_001090f4(LayoutScreen &, int);
void FUN_00109a44(LayoutScreen &, const char *, int);
}

/* Loads the layout of the NPC list and clears the counts of every kind. */
extern "C" void FUN_002c28fc(NpcList *self)
{
    FUN_00109a44(*self, "data/menu/npc_list/npc_list.lay", 0);
    FUN_001090f4(*self, -2);
    FUN_00108e6c(DAT_003ac028, *self);
    for (int i = 0; i < NPC_KINDS; i++) {
        self->total[i] = 0;
        self->done[i] = 0;
    }
}
