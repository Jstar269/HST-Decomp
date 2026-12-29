/* HSTMATCH module=EBOOT.BIN start=0x000eed74 end=0x000eee60 symbol=FUN_000eed74 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): type the layer and item lists of the pane and index them; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" PaneItemDef DAT_002d7054[];
extern "C" float DAT_002d6c9c;
extern "C" char DAT_002d7084[];
extern "C" void *DAT_002d7028[];
extern "C" char DAT_00307914[];

extern "C" void FUN_00102e38(void *);
extern "C" void FUN_00104118(void *, void *, int);
extern "C" void FUN_00103540(void *, float);
extern "C" void FUN_001037c8(void *, int);
extern "C" PaneLayer *FUN_001039d8(void *, void *, int);
extern "C" PaneItem *FUN_001026b8(PaneLayer *, void *);
extern "C" void FUN_000eee98(void *);

/* SmallPane constructor: loads the layout, its layer and 4 named items, then shows the pane. */
extern "C" SmallPane *FUN_000eed74(SmallPane *self)
{
    int i;

    FUN_00102e38(self);
    self->base.vtbl = &DAT_00307914;
    FUN_00104118(self, DAT_002d7084, 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, 0xffffff05);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d7028[i], 0);
    }
    for (i = 0; i < SMALL_PANE_ITEM_COUNT; i++) {
        PaneItemDef *def = &DAT_002d7054[i];
        PaneItem *item = FUN_001026b8(self->layer[def->layer], def->name);
        self->item[i] = item;
        def->value = item->unk24;
    }
    FUN_000eee98(self);
    return self;
}
