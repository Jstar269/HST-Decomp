/* HSTMATCH module=EBOOT.BIN start=0x000f051c end=0x000f0644 symbol=FUN_000f051c lang=c++ data=0x002d7428 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002d7428-0x002d7453) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/ingame_panes.h"

extern "C" void FUN_00102e38(AcePane *self);
extern "C" void FUN_00104118(AcePane *self, char *name, int flag);
extern "C" void FUN_00103540(AcePane *self, float value);
extern "C" void FUN_001037c8(AcePane *self, int value);
extern "C" PaneLayer *FUN_001039d8(AcePane *self, char *src, int flag);
extern "C" PaneQuad *FUN_001026b8(PaneLayer *layer, char *name);
extern "C" void FUN_000f0938(AcePane *self);
extern "C" char DAT_003078b4[];
extern "C" float DAT_002d6c9c;
extern "C" char *DAT_002d73dc[];
extern "C" PaneItemDef DAT_002d73f8[];

/* Ace pane constructor: loads inpane_ace.lay, its two layers and four named quad items. */
extern "C" AcePane *FUN_000f051c(AcePane *self)
{
    FUN_00102e38(self);
    self->base.vtbl = &DAT_003078b4;
    FUN_00104118(self, "data/menu/inpane/inp_ingame/inpane_ace.lay", 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    for (int i = 0; i < ACE_LAYER_COUNT; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d73dc[i], 0);
    }
    for (int i = 0; i < ACE_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_002d73f8[i];
        int layer = e->layer;
        PaneQuad *h = FUN_001026b8(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->value;
        self->item_y[i] = (float)self->item[i]->y0;
    }
    FUN_000f0938(self);
    self->unk80 = 0x3f800000;
    return self;
}
