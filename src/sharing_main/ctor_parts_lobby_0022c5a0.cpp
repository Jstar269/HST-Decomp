/* HSTMATCH module=hstp_trans_main.prx start=0x0022c5a0 end=0x0022c6d0 symbol=FUN_0022c5a0 lang=c++ data=0x003989c4 */
/* Clone of src/eboot/ctor_parts_lobby_0021d02c.cpp (hstclone.py tag c21sn35s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x003989c4-0x003989e1) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/parts_pane.h"

extern "C" void FUN_0010873c(PartsPane *self);
extern "C" void FUN_00109a44(PartsPane *self, char *name, int flag);
extern "C" void FUN_00108e6c(float value, PartsPane *self);
extern "C" PartsLayer *FUN_00109304(PartsPane *self, char *src, int flag);
extern "C" PaneItem *FUN_00108124(PartsLayer *layer, char *name);
extern "C" void FUN_0022c8b4(PartsPane *self, int selected);
extern "C" void FUN_0022c934(PartsPane *self);
extern "C" char DAT_003b2a30[];
extern "C" float DAT_00398354;
extern "C" char *DAT_00398920[];
extern "C" PaneItemDef DAT_00398948[];

/* Parts pane constructor: loads partslay.lay with its three layers and nine items, then shows the first layer. */
extern "C" PartsPane *FUN_0022c5a0(PartsPane *self)
{
    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b2a30;
    FUN_00109a44(self, "data/menu/parts/partslay.lay", 0);
    FUN_00108e6c(10.0f + DAT_00398354, self);
    for (int i = 0; i < PARTS_LAYER_COUNT; i++) {
        self->layer[i] = FUN_00109304(self, DAT_00398920[i], 0);
    }
    for (int i = 0; i < PARTS_ITEM_COUNT; i++) {
        PaneItemDef *e = &DAT_00398948[i];
        int layer = e->layer;
        PaneItem *h = FUN_00108124(self->layer[layer], e->name);
        self->item[i] = h;
        e->value = h->unk24;
    }
    self->mode = 0;
    self->variant = 0;
    self->timer = PARTS_TIMER_OFF;
    self->active = 0;
    self->sound = PARTS_NO_SOUND;
    FUN_0022c8b4(self, 0);
    FUN_0022c934(self);
    return self;
}
