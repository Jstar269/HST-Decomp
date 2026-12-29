/* HSTMATCH module=EBOOT.BIN start=0x002215b8 end=0x002216c4 symbol=FUN_002215b8 lang=c++ data=0x002f0d9c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002f0d9c-0x002f0dc8) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/lay_pane.h"
#include "hst/inp_panes.h"

extern "C" void FUN_00102e38(void *self);
extern "C" void FUN_00104118(void *self, char *name, int flag);
extern "C" void FUN_00103540(void *self, float value);
extern "C" PaneEnt *FUN_001039d8(void *self, void *src, int flag);
extern "C" PaneItem *FUN_001026b8(void *model, char *name);
extern "C" void FUN_002217b8(void *self);
extern "C" char DAT_00309684[];
extern "C" float DAT_002eff88;
extern "C" char *DAT_002f0d5c[]; /* names of the two layout parts */
/* Where to look up a named model: part index, model name, and the value read back from it. */
extern "C" PaneItemDef DAT_002f0d70[];

/* Pane constructor: load the layout, then resolve the two parts and the three named models. */
extern "C" PaneB *FUN_002215b8(PaneB *pane)
{
    FUN_00102e38(pane);
    pane->vtable = &DAT_00309684;
    FUN_00104118(pane, "data/menu/lobby/lobbyinpane/gekituyolay.lay", 0);
    FUN_00103540(pane, DAT_002eff88);
    for (int i = 0; i < 2; i++) {
        pane->ent[i] = FUN_001039d8(pane, DAT_002f0d5c[i], 0);
    }
    for (int i = 0; i < 3; i++) {
        PaneItemDef *e = &DAT_002f0d70[i];
        int layer = e->layer;
        PaneItem *h = FUN_001026b8(pane->ent[layer], e->name);
        pane->handle[i] = h;
        e->value = h->unk24;
    }
    pane->timer = PANE_TIMER_IDLE;
    pane->hold = 0;
    FUN_002217b8(pane);
    return pane;
}
