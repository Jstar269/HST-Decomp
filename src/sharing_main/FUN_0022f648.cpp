/* HSTMATCH module=hstp_trans_main.prx start=0x0022f648 end=0x0022f748 symbol=FUN_0022f648 lang=c++ data=0x00398f20 */
/* Clone of src/eboot/FUN_002200d4.cpp (hstclone.py tag c25unfold): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x00398f20-0x00398f48) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_0010873c(void *self);
extern "C" void FUN_00109a44(void *self, const char *name, int flag);
extern "C" void FUN_00108e6c(void *self, float value);
extern "C" void FUN_001090f4(void *self, int mode);
extern "C" PaneLayer *FUN_00109304(void *self, void *src, int flag);
extern "C" PaneItem *FUN_00108124(PaneLayer *model, const char *name);
extern "C" void FUN_0022f8ac(void *self);
extern "C" char DAT_003b29b0[];
extern "C" void *DAT_00398ee0[];
/* Table row: index of the source object to search, the name to look up, and where the result word is stored. */
extern "C" PaneItemDef DAT_00398ef4[3];
#define ENTRY_COUNT 3 /* rows in the lookup table */

/* Constructor of a layout pane: loads its layout file, resolves the named parts through the table and
   leaves the timer idle. */
extern "C" void *FUN_0022f648(LobbyAddPane *self)
{
    FUN_0010873c(self);
    self->base.vtbl = &DAT_003b29b0;
    self->unk70 = 0;
    FUN_00109a44(self, "data/menu/lobby/lobby_add/addlayout.lay", 0);
    FUN_00108e6c(self, 1110.0f);
    FUN_001090f4(self, 18);
    int i;
    for (i = 0; i < 1; i++) {
        self->layers[i] = FUN_00109304(self, DAT_00398ee0[i], 0);
    }
    for (i = 0; i < ENTRY_COUNT; i++) {
        PaneItemDef *def = &DAT_00398ef4[i];
        PaneItem *item = FUN_00108124(self->layers[def->layer], def->name);
        self->items[i] = item;
        def->value = item->unk24;
    }
    self->timer = -1; /* timer: idle */
    self->unk74 = 0;
    FUN_0022f8ac(self);
    return self;
}
