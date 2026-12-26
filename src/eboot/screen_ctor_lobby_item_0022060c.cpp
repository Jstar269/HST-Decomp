/* HSTMATCH module=EBOOT.BIN start=0x0022060c end=0x00220704 symbol=FUN_0022060c lang=c++ */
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
extern char DAT_003096c4[];          /* this screen's virtual table */
extern char DAT_002f0bc4[];          /* layout file "data/menu/lobby/lobby_item/lobby_item.lay" */
extern float DAT_002eff88;
extern const char *DAT_002f0b8c[1];  /* layer names */
extern PartDesc DAT_002f0ba4[2];
void FUN_00102e38(LobbyItemScreen *);
void FUN_00104118(LobbyItemScreen *, const char *, int);
void FUN_00103540(LobbyItemScreen *, float);
int FUN_001039d8(LobbyItemScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
void FUN_00220b4c(LobbyItemScreen *);
}

/* Constructor of the lobby's item screen: loads the layout, its layer and two parts. */
extern "C" LobbyItemScreen *FUN_0022060c(LobbyItemScreen *self)
{
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_003096c4;
    FUN_00104118(self, DAT_002f0bc4, 0);
    FUN_00103540(self, DAT_002eff88);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002f0b8c[i], 0);
    }
    for (i = 0; i < 2; i++) {
        PartDesc *desc = &DAT_002f0ba4[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk5c = 0;
    self->unk60 = 0;
    self->unk64 = -1;
    self->scale = 1.0f;
    FUN_00220b4c(self);
    return self;
}
