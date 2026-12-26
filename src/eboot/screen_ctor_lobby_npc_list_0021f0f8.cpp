/* HSTMATCH module=EBOOT.BIN start=0x0021f0f8 end=0x0021f1f4 symbol=FUN_0021f0f8 lang=c++ */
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
extern char DAT_00309724[];          /* this screen's virtual table */
extern char DAT_002f0920[];          /* layout file "data/menu/lobby/lobby_npclist/lobby_npclist.lay" */
extern float DAT_002eff88;
extern const char *DAT_002f08e4[1];  /* layer names */
extern PartDesc DAT_002f0904[2];
void FUN_00102e38(LobbyNpcListScreen *);
void FUN_00104118(LobbyNpcListScreen *, const char *, int);
void FUN_00103540(LobbyNpcListScreen *, float);
int FUN_001039d8(LobbyNpcListScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
void FUN_0021f2d4(LobbyNpcListScreen *);
}

/* Constructor of the lobby's NPC list screen: loads the layout, its layer and two parts. */
extern "C" LobbyNpcListScreen *FUN_0021f0f8(LobbyNpcListScreen *self)
{
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_00309724;
    FUN_00104118(self, DAT_002f0920, 0);
    FUN_00103540(self, 10.0f + DAT_002eff88);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002f08e4[i], 0);
    }
    for (i = 0; i < 2; i++) {
        PartDesc *desc = &DAT_002f0904[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk5c = -1;
    self->unk70 = 0;
    self->unk60 = -1;
    FUN_0021f2d4(self);
    return self;
}
