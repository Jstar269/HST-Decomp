/* HSTMATCH module=hstp_trans_main.prx start=0x000f7ad8 end=0x000f7c10 symbol=FUN_000f7ad8 lang=c++ data=0x0037e78c */
/* Clone of src/eboot/ctor_two_tables_000f2410.cpp (hstclone.py tag c21sn2s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x0037e78c-0x0037e7b8) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/sabu_pane.h"

extern "C" void FUN_0010873c(SabuPane *self);
extern "C" void FUN_00109a44(SabuPane *self, char *name, int flag);
extern "C" void FUN_00108e6c(SabuPane *self, float value);
extern "C" void FUN_001090f4(SabuPane *self, int value);
extern "C" PosLayer *FUN_00109304(SabuPane *self, char *src, int flag);
extern "C" PaneItem *FUN_00108124(PosLayer *layer, char *name);
extern "C" void FUN_000f7c18(SabuPane *self);
extern "C" char DAT_003b0ae0[];
extern "C" float DAT_0037da74;
extern "C" char *DAT_0037e6cc[];
extern "C" PaneItemDef DAT_0037e720[];

/* Sabu pane constructor: loads inpane_sabu.lay, its three layers and nine named items. */
extern "C" SabuPane *FUN_000f7ad8(SabuPane *self)
{
    FUN_0010873c(self);
    self->vtbl = &DAT_003b0ae0;
    FUN_00109a44(self, "data/menu/inpane/inp_ingame/inpane_sabu.lay", 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    for (int i = 0; i < SABU_LAYER_COUNT; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037e6cc[i], 0);
    }
    for (int i = 0; i < SABU_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_0037e720[i];
        int layer = e->layer;
        PaneItem *h = FUN_00108124(self->layer[layer], e->name);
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
    FUN_000f7c18(self);
    return self;
}
