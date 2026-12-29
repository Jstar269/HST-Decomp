/* HSTMATCH module=EBOOT.BIN start=0x000eea78 end=0x000eeb64 symbol=FUN_000eea78 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): type the layer and item lists of the pane and index them; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" PaneItemDef DAT_002d6f44[];
extern "C" float DAT_002d6c9c;
extern "C" char DAT_002d6fec[];
extern "C" void *DAT_002d6ea4[];
extern "C" char DAT_00307934[];

extern "C" void FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, void *, int);
extern "C" void FUN_00103540(void *, float);
extern "C" void FUN_001037c8(void *, int);
extern "C" PaneLayer *FUN_001039d8(void *, void *, int);
extern "C" PaneItem *FUN_001026b8(PaneLayer *, void *);
extern "C" void FUN_000eec94(void *);

/* SlotPane constructor: loads the layout, its layer and 14 named items, then shows the pane. */
extern "C" SlotPane *FUN_000eea78(SlotPane *self)
{
    int i;

    FUN_00102e38(self);
    self->base.vtbl = &DAT_00307934;
    FUN_00104118(self, DAT_002d6fec, 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, 0xffffff05);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d6ea4[i], 0);
    }
    for (i = 0; i < SLOT_PANE_ITEM_COUNT; i++) {
        PaneItemDef *def = &DAT_002d6f44[i];
        PaneItem *item = FUN_001026b8(self->layer[def->layer], def->name);
        self->item[i] = item;
        def->value = item->unk24;
    }
    FUN_000eec94(self);
    return self;
}
