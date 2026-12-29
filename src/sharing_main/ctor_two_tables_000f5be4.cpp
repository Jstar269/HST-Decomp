/* HSTMATCH module=hstp_trans_main.prx start=0x000f5be4 end=0x000f5d0c symbol=FUN_000f5be4 lang=c++ data=0x0037e200 */
/* Clone of src/eboot/ctor_two_tables_000f051c.cpp (hstclone.py tag c21sn2s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x0037e200-0x0037e22b) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/ingame_panes.h"

extern "C" void FUN_0010873c(AcePane *self);
extern "C" void FUN_00109a44(AcePane *self, char *name, int flag);
extern "C" void FUN_00108e6c(AcePane *self, float value);
extern "C" void FUN_001090f4(AcePane *self, int value);
extern "C" PaneLayer *FUN_00109304(AcePane *self, char *src, int flag);
extern "C" PaneQuad *FUN_00108124(PaneLayer *layer, char *name);
extern "C" void FUN_000f6000(AcePane *self);
extern "C" char DAT_003b0b80[];
extern "C" float DAT_0037da74;
extern "C" char *DAT_0037e1b4[];
extern "C" PaneItemDef DAT_0037e1d0[];

/* Ace pane constructor: loads inpane_ace.lay, its two layers and four named quad items. */
extern "C" AcePane *FUN_000f5be4(AcePane *self)
{
    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b0b80;
    FUN_00109a44(self, "data/menu/inpane/inp_ingame/inpane_ace.lay", 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    for (int i = 0; i < ACE_LAYER_COUNT; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037e1b4[i], 0);
    }
    for (int i = 0; i < ACE_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_0037e1d0[i];
        int layer = e->layer;
        PaneQuad *h = FUN_00108124(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->value;
        self->item_y[i] = (float)self->item[i]->y0;
    }
    FUN_000f6000(self);
    self->unk80 = 0x3f800000;
    return self;
}
