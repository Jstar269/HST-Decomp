/* HSTMATCH module=hstp_trans_main.prx start=0x000f6ef0 end=0x000f7074 symbol=FUN_000f6ef0 lang=c++ */
/* Twin of src/eboot/screen_ctor_shot_point_ingame_000f1828.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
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
extern char DAT_003b0b20[];          /* this screen's virtual table */
extern char DAT_0037e5dc[];          /* layout file "data/menu/inpane/inp_ingame/inp_shotpoint.lay" */
extern float DAT_0037da74;
extern const char *DAT_0037e57c[1];  /* layer names */
extern PartDesc DAT_0037e5a8[4];
void FUN_0010873c(ShotPointScreen *);
void FUN_00109a44(ShotPointScreen *, const char *, int);
void FUN_00108e6c(ShotPointScreen *, float);
void FUN_001090f4(ShotPointScreen *, int);
int FUN_00109304(ShotPointScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
void FUN_000f70ac(ShotPointScreen *, float);
void FUN_000f719c(ShotPointScreen *, float, int);
void FUN_000f7200(ShotPointScreen *, float, int);
void FUN_000f707c(ShotPointScreen *);
}

/* Constructor of the in-game shot point screen: loads the layout, its layer and four parts, then sets the
   starting values. */
extern "C" ShotPointScreen *FUN_000f6ef0(ShotPointScreen *self)
{
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b0b20;
    FUN_00109a44(self, DAT_0037e5dc, 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037e57c[i], 0);
    }
    for (i = 0; i < 4; i++) {
        PartDesc *desc = &DAT_0037e5a8[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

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
    FUN_000f70ac(self, 100.0f);
    FUN_000f719c(self, 0.0f, 0);
    FUN_000f719c(self, 0.0f, 1);
    FUN_000f719c(self, 0.0f, 2);
    FUN_000f7200(self, 100.0f, 1);
    FUN_000f707c(self);
    return self;
}
