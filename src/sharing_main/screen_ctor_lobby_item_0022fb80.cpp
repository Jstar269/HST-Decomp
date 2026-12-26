/* HSTMATCH module=hstp_trans_main.prx start=0x0022fb80 end=0x0022fc78 symbol=FUN_0022fb80 lang=c++ */
/* Twin of src/eboot/screen_ctor_lobby_item_0022060c.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/near_miss_0022060c.c, restructured; exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The screen object built here. */
struct LobbyItemScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x58];
    int unk5c;               /* 0x5c */
    int unk60;               /* 0x60 */
    int unk64;               /* 0x64 */
    float scale;             /* 0x68 */
    int layer[1];            /* 0x6c layers loaded from the layout */
    PartList<2> part;        /* 0x70 */
};

extern "C" {
extern char DAT_003b2990[];          /* this screen's virtual table */
extern char DAT_00398f90[];          /* layout file "data/menu/lobby/lobby_item/lobby_item.lay" */
extern float DAT_00398354;
extern const char *DAT_00398f58[1];  /* layer names */
extern PartDesc DAT_00398f70[2];
void FUN_0010873c(LobbyItemScreen *);
void FUN_00109a44(LobbyItemScreen *, const char *, int);
void FUN_00108e6c(LobbyItemScreen *, float);
int FUN_00109304(LobbyItemScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
void FUN_002300c0(LobbyItemScreen *);
}

/* Constructor of the lobby's item screen: loads the layout, its layer and two parts. */
extern "C" LobbyItemScreen *FUN_0022fb80(LobbyItemScreen *self)
{
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b2990;
    FUN_00109a44(self, DAT_00398f90, 0);
    FUN_00108e6c(self, DAT_00398354);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_00398f58[i], 0);
    }
    for (i = 0; i < 2; i++) {
        PartDesc *desc = &DAT_00398f70[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk5c = 0;
    self->unk60 = 0;
    self->unk64 = -1;
    self->scale = 1.0f;
    FUN_002300c0(self);
    return self;
}
