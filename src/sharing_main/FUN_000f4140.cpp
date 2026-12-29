/* HSTMATCH module=hstp_trans_main.prx start=0x000f4140 end=0x000f422c symbol=FUN_000f4140 lang=c++ */
/* Clone of src/eboot/FUN_000eea78.cpp (hstclone.py tag c25unfold): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): type the layer and item lists of the pane and index them; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

extern "C" PaneItemDef DAT_0037dd1c[];
extern "C" float DAT_0037da74;
extern "C" char DAT_0037ddc4[];
extern "C" void *DAT_0037dc7c[];
extern "C" char DAT_003b0c00[];

extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" PaneLayer *FUN_00109304(void *, void *, int);
extern "C" PaneItem *FUN_00108124(PaneLayer *, void *);
extern "C" void FUN_000f435c(void *);

/* SlotPane constructor: loads the layout, its layer and 14 named items, then shows the pane. */
extern "C" SlotPane *FUN_000f4140(SlotPane *self)
{
    int i;

    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b0c00;
    FUN_00109a44(self, DAT_0037ddc4, 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, 0xffffff05);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037dc7c[i], 0);
    }
    for (i = 0; i < SLOT_PANE_ITEM_COUNT; i++) {
        PaneItemDef *def = &DAT_0037dd1c[i];
        PaneItem *item = FUN_00108124(self->layer[def->layer], def->name);
        self->item[i] = item;
        def->value = item->unk24;
    }
    FUN_000f435c(self);
    return self;
}
