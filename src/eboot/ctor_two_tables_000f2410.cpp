/* HSTMATCH module=EBOOT.BIN start=0x000f2410 end=0x000f2548 symbol=FUN_000f2410 lang=c++ data=0x002d79b4 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d79b4-0x002d79e0) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/sabu_pane.h"

extern "C" void FUN_00102e38(SabuPane *self);
extern "C" void FUN_00104118(SabuPane *self, char *name, int flag);
extern "C" void FUN_00103540(SabuPane *self, float value);
extern "C" void FUN_001037c8(SabuPane *self, int value);
extern "C" PosLayer *FUN_001039d8(SabuPane *self, char *src, int flag);
extern "C" PaneItem *FUN_001026b8(PosLayer *layer, char *name);
extern "C" void FUN_000f2550(SabuPane *self);
extern "C" char DAT_00307814[];
extern "C" float DAT_002d6c9c;
extern "C" char *DAT_002d78f4[];
extern "C" PaneItemDef DAT_002d7948[];

/* Sabu pane constructor: loads inpane_sabu.lay, its three layers and nine named items. */
extern "C" SabuPane *FUN_000f2410(SabuPane *self)
{
    FUN_00102e38(self);
    self->vtbl = &DAT_00307814;
    FUN_00104118(self, "data/menu/inpane/inp_ingame/inpane_sabu.lay", 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    for (int i = 0; i < SABU_LAYER_COUNT; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d78f4[i], 0);
    }
    for (int i = 0; i < SABU_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_002d7948[i];
        int layer = e->layer;
        PaneItem *h = FUN_001026b8(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->unk24;
    }
    self->counter = 0;
    self->unk8c = 0;
    self->weight[0] = 0.0f;
    self->shown[0] = 0;
    self->weight[1] = 0.0f;
    self->shown[1] = 0;
    self->weight[2] = 0.0f;
    self->shown[2] = 0;
    self->mode = 2;
    self->unka4 = 0;
    FUN_000f2550(self);
    return self;
}
