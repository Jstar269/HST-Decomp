/* HSTMATCH module=EBOOT.BIN start=0x000ee6d4 end=0x000ee7f8 symbol=FUN_000ee6d4 lang=c++ data=0x002d6e6c */
/* Reconstruction by an AI agent from the disassembly (structure taken from the sibling ctor_two_tables_000f13e8.cpp); corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d6e6c-0x002d6e97) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_00102e38(ReplayPane *self);
extern "C" void FUN_00104118(ReplayPane *self, char *name, int flag);
extern "C" void FUN_00103540(ReplayPane *self, float value);
extern "C" void FUN_001037c8(ReplayPane *self, int v);
extern "C" PaneLayer *FUN_001039d8(ReplayPane *self, char *src, int flag);
extern "C" PaneItem *FUN_001026b8(PaneLayer *layer, char *name);
extern "C" void FUN_000ffc3c(PaneItem *item, int v);
extern "C" void FUN_000ee860(ReplayPane *self);
extern "C" char DAT_00307954[];
extern "C" float DAT_002d6c9c;
extern "C" char *DAT_002d6d3c[];
extern "C" PaneItemDef DAT_002d6ddc[];

#define ITEM_PRIORITY (-250)

/* Replay pane constructor: loads inp_replay.lay, its five layers and twelve named items, then shows it. */
extern "C" ReplayPane *FUN_000ee6d4(ReplayPane *self)
{
    FUN_00102e38(self);
    self->base.vtbl = &DAT_00307954;
    FUN_00104118(self, "data/menu/inpane/inp_replay/inp_replay.lay", 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    for (int i = 0; i < REPLAY_LAYER_COUNT; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d6d3c[i], 0);
    }
    for (int i = 0; i < REPLAY_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_002d6ddc[i];
        int layer = e->layer;
        PaneItem *h = FUN_001026b8(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->unk24;
        FUN_000ffc3c(self->item[i], ITEM_PRIORITY);
    }
    self->unkA0 = self->item[10]->unk20;
    FUN_000ee860(self);
    return self;
}
