/* HSTMATCH module=hstp_trans_main.prx start=0x000f3d9c end=0x000f3ec0 symbol=FUN_000f3d9c lang=c++ data=0x0037dc44 */
/* Clone of src/eboot/ctor_two_tables_000ee6d4.cpp (hstclone.py tag c21sn4s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x0037dc44-0x0037dc6f) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_0010873c(ReplayPane *self);
extern "C" void FUN_00109a44(ReplayPane *self, char *name, int flag);
extern "C" void FUN_00108e6c(ReplayPane *self, float value);
extern "C" void FUN_001090f4(ReplayPane *self, int v);
extern "C" PaneLayer *FUN_00109304(ReplayPane *self, char *src, int flag);
extern "C" PaneItem *FUN_00108124(PaneLayer *layer, char *name);
extern "C" void FUN_00105570(PaneItem *item, int v);
extern "C" void FUN_000f3f28(ReplayPane *self);
extern "C" char DAT_003b0c20[];
extern "C" float DAT_0037da74;
extern "C" char *DAT_0037db14[];
extern "C" PaneItemDef DAT_0037dbb4[];

#define ITEM_PRIORITY (-250)

/* Replay pane constructor: loads inp_replay.lay, its five layers and twelve named items, then shows it. */
extern "C" ReplayPane *FUN_000f3d9c(ReplayPane *self)
{
    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b0c20;
    FUN_00109a44(self, "data/menu/inpane/inp_replay/inp_replay.lay", 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    for (int i = 0; i < REPLAY_LAYER_COUNT; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037db14[i], 0);
    }
    for (int i = 0; i < REPLAY_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_0037dbb4[i];
        int layer = e->layer;
        PaneItem *h = FUN_00108124(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->unk24;
        FUN_00105570(self->item[i], ITEM_PRIORITY);
    }
    self->unkA0 = self->item[10]->unk20;
    FUN_000f3f28(self);
    return self;
}
