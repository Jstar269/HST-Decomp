/* HSTMATCH module=EBOOT.BIN start=0x0021d02c end=0x0021d15c symbol=FUN_0021d02c lang=c++ data=0x002f05f8 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002f05f8-0x002f0615) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/parts_pane.h"

extern "C" void FUN_00102e38(PartsPane *self);
extern "C" void FUN_00104118(PartsPane *self, char *name, int flag);
extern "C" void FUN_00103540(float value, PartsPane *self);
extern "C" PartsLayer *FUN_001039d8(PartsPane *self, char *src, int flag);
extern "C" PaneItem *FUN_001026b8(PartsLayer *layer, char *name);
extern "C" void FUN_0021d340(PartsPane *self, int selected);
extern "C" void FUN_0021d3c0(PartsPane *self);
extern "C" char DAT_00309764[];
extern "C" float DAT_002eff88;
extern "C" char *DAT_002f0554[];
extern "C" PaneItemDef DAT_002f057c[];

/* Parts pane constructor: loads partslay.lay with its three layers and nine items, then shows the first layer. */
extern "C" PartsPane *FUN_0021d02c(PartsPane *self)
{
    FUN_00102e38(self);
    self->base.vtbl = &DAT_00309764;
    FUN_00104118(self, "data/menu/parts/partslay.lay", 0);
    FUN_00103540(10.0f + DAT_002eff88, self);
    for (int i = 0; i < PARTS_LAYER_COUNT; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002f0554[i], 0);
    }
    for (int i = 0; i < PARTS_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_002f057c[i];
        int layer = e->layer;
        PaneItem *h = FUN_001026b8(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->unk24;
    }
    self->mode = 0;
    self->variant = 0;
    self->timer = PARTS_TIMER_OFF;
    self->active = 0;
    self->sound = PARTS_NO_SOUND;
    FUN_0021d340(self, 0);
    FUN_0021d3c0(self);
    return self;
}
