/* HSTMATCH module=hstp_trans_main.prx start=0x0022e66c end=0x0022e768 symbol=FUN_0022e66c lang=c++ */
/* Twin of src/eboot/screen_ctor_lobby_npc_list_0021f0f8.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/near_miss_0021f0f8.c, restructured; exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The screen object built here. */
struct LobbyNpcListScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x58];
    int unk5c;               /* 0x5c */
    int unk60;               /* 0x60 */
    int layer[1];            /* 0x64 layers loaded from the layout */
    PartList<2> part;        /* 0x68 */
    unsigned char unk70;     /* 0x70 */
};

extern "C" {
extern char DAT_003b29f0[];          /* this screen's virtual table */
extern char DAT_00398cec[];          /* layout file "data/menu/lobby/lobby_npclist/lobby_npclist.lay" */
extern float DAT_00398354;
extern const char *DAT_00398cb0[1];  /* layer names */
extern PartDesc DAT_00398cd0[2];
void FUN_0010873c(LobbyNpcListScreen *);
void FUN_00109a44(LobbyNpcListScreen *, const char *, int);
void FUN_00108e6c(LobbyNpcListScreen *, float);
int FUN_00109304(LobbyNpcListScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
void FUN_0022e848(LobbyNpcListScreen *);
}

/* Constructor of the lobby's NPC list screen: loads the layout, its layer and two parts. */
extern "C" LobbyNpcListScreen *FUN_0022e66c(LobbyNpcListScreen *self)
{
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b29f0;
    FUN_00109a44(self, DAT_00398cec, 0);
    FUN_00108e6c(self, 10.0f + DAT_00398354);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_00398cb0[i], 0);
    }
    for (i = 0; i < 2; i++) {
        PartDesc *desc = &DAT_00398cd0[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk5c = -1;
    self->unk70 = 0;
    self->unk60 = -1;
    FUN_0022e848(self);
    return self;
}
