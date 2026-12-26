/* HSTMATCH module=EBOOT.BIN start=0x000f1828 end=0x000f19ac symbol=FUN_000f1828 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/ctor_table_float_000f1828.cpp, restructured; exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The screen object built here. */
struct ShotPointScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x50];
    int layer[1];            /* 0x54 layers loaded from the layout */
    PartList<4> part;        /* 0x58 */
    Sprite *unk68;           /* 0x68 */
    Sprite *unk6c;           /* 0x6c */
    float unk70;             /* 0x70 */
    int unk74;               /* 0x74 */
    char unk78;              /* 0x78 */
    char unk79;              /* 0x79 */
    char pad7a[2];
    float unk7c;             /* 0x7c */
};

extern "C" {
extern char DAT_00307854[];          /* this screen's virtual table */
extern char DAT_002d7804[];          /* layout file "data/menu/inpane/inp_ingame/inp_shotpoint.lay" */
extern float DAT_002d6c9c;
extern const char *DAT_002d77a4[1];  /* layer names */
extern PartDesc DAT_002d77d0[4];
void FUN_00102e38(ShotPointScreen *);
void FUN_00104118(ShotPointScreen *, const char *, int);
void FUN_00103540(ShotPointScreen *, float);
void FUN_001037c8(ShotPointScreen *, int);
int FUN_001039d8(ShotPointScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
void FUN_000f19e4(ShotPointScreen *, float);
void FUN_000f1ad4(ShotPointScreen *, float, int);
void FUN_000f1b38(ShotPointScreen *, float, int);
void FUN_000f19b4(ShotPointScreen *);
}

/* Constructor of the in-game shot point screen: loads the layout, its layer and four parts, then sets the
   starting values. */
extern "C" ShotPointScreen *FUN_000f1828(ShotPointScreen *self)
{
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_00307854;
    FUN_00104118(self, DAT_002d7804, 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d77a4[i], 0);
    }
    for (i = 0; i < 4; i++) {
        PartDesc *desc = &DAT_002d77d0[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk68 = self->part[2]->sprite;
    self->unk6c = self->part[3]->sprite;
    self->unk70 = self->part[0]->unk04;
    self->unk78 = 0;
    self->unk74 = 0;
    self->unk7c = 0.01f;
    self->unk79 = 0;
    FUN_000f19e4(self, 100.0f);
    FUN_000f1ad4(self, 0.0f, 0);
    FUN_000f1ad4(self, 0.0f, 1);
    FUN_000f1ad4(self, 0.0f, 2);
    FUN_000f1b38(self, 100.0f, 1);
    FUN_000f19b4(self);
    return self;
}
