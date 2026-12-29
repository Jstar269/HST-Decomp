/* HSTMATCH module=hstp_trans_main.prx start=0x00230b2c end=0x00230c38 symbol=FUN_00230b2c lang=c++ data=0x00399168 */
/* Clone of src/eboot/ctor_models_002215b8.cpp (hstclone.py tag ds1011s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x00399168-0x00399194) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/lay_pane.h"
#include "hst/inp_panes.h"

extern "C" void FUN_0010873c(void *self);
extern "C" void FUN_00109a44(void *self, char *name, int flag);
extern "C" void FUN_00108e6c(void *self, float value);
extern "C" PaneEnt *FUN_00109304(void *self, void *src, int flag);
extern "C" PaneItem *FUN_00108124(void *model, char *name);
extern "C" void FUN_00230d2c(void *self);
extern "C" char DAT_003b2950[];
extern "C" float DAT_00398354;
extern "C" char *DAT_00399128[]; /* names of the two layout parts */
/* Where to look up a named model: part index, model name, and the value read back from it. */
extern "C" PaneItemDef DAT_0039913c[];

/* Pane constructor: load the layout, then resolve the two parts and the three named models. */
extern "C" PaneB *FUN_00230b2c(PaneB *pane)
{
    FUN_0010873c(pane);
    pane->vtable = &DAT_003b2950;
    FUN_00109a44(pane, "data/menu/lobby/lobbyinpane/gekituyolay.lay", 0);
    FUN_00108e6c(pane, DAT_00398354);
    for (int i = 0; i < 2; i++) {
        pane->ent[i] = FUN_00109304(pane, DAT_00399128[i], 0);
    }
    for (int i = 0; i < 3; i++) {
        PaneItemDef *e = &DAT_0039913c[i];
        int layer = e->layer;
        PaneItem *h = FUN_00108124(pane->ent[layer], e->name);
        pane->handle[i] = h;
        e->value = h->unk24;
    }
    pane->timer = PANE_TIMER_IDLE;
    pane->hold = 0;
    FUN_00230d2c(pane);
    return pane;
}
