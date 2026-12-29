/* HSTMATCH module=hstp_trans_main.prx start=0x000f443c end=0x000f4528 symbol=FUN_000f443c lang=c++ */
/* Clone of src/eboot/FUN_000eed74.cpp (hstclone.py tag c25unfold): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): type the layer and item lists of the pane and index them; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" PaneItemDef DAT_0037de2c[];
extern "C" float DAT_0037da74;
extern "C" char DAT_0037de5c[];
extern "C" void *DAT_0037de00[];
extern "C" char DAT_003b0be0[];

extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" PaneLayer *FUN_00109304(void *, void *, int);
extern "C" PaneItem *FUN_00108124(PaneLayer *, void *);
extern "C" void FUN_000f4560(void *);

/* SmallPane constructor: loads the layout, its layer and 4 named items, then shows the pane. */
extern "C" SmallPane *FUN_000f443c(SmallPane *self)
{
    int i;

    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b0be0;
    FUN_00109a44(self, DAT_0037de5c, 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, 0xffffff05);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037de00[i], 0);
    }
    for (i = 0; i < SMALL_PANE_ITEM_COUNT; i++) {
        PaneItemDef *def = &DAT_0037de2c[i];
        PaneItem *item = FUN_00108124(self->layer[def->layer], def->name);
        self->item[i] = item;
        def->value = item->unk24;
    }
    FUN_000f4560(self);
    return self;
}
