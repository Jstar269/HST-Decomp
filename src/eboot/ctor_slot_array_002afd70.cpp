/* HSTMATCH module=EBOOT.BIN start=0x002afd70 end=0x002afeac symbol=__ct__7NpcListFPv lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): C++, a real constructor of NpcList (hst/npc_list.h) with its bases and members; exact match verified; names and types await human review. */
#include "hst/npc_list.h"
#pragma RTTI off
#pragma exceptions off
#define NPC_ROWS_RESERVE 20   /* room for rows made for every kind */

extern "C" {
void FUN_0001f21c(void *owner, DrawNode *node);
void FUN_002b3a34(RowVec *rows, unsigned count);
void FUN_002b2e3c(NpcList *self);
}

/* Builds the bases and members, clears the state, makes room in every list and loads the layouts. */
NpcList::NpcList(void *owner)
{
    unk168 = 0;
    closing = 0;
    unk169 = 0;
    unk38a = 0;
    unk400 = 0;
    spot = 0;
    spotResult = 0;
    hasSpot = 0;
    unk418 = 0;
    parent = 0;
    unk408 = 0;
    level = -1;
    FUN_0001f21c(owner, this);
    for (int i = 0; i < NPC_KINDS; i++) {
        if (rows[i].cap < NPC_ROWS_RESERVE)
            FUN_002b3a34(&rows[i], NPC_ROWS_RESERVE);
        cursor[i] = 0;
        scroll[i] = 0;
    }
    FUN_002b2e3c(this);
    lobbyClear = new NpcListClear;
}
