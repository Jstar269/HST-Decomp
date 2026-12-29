/* HSTMATCH module=EBOOT.BIN start=0x00220f00 end=0x00221014 symbol=FUN_00220f00 lang=c++ data=0x002f0d14 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002f0d14-0x002f0d3d) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_00102e38(void *self);
extern "C" void FUN_00104118(void *self, char *name, int flag);
extern "C" void FUN_00103540(void *self, float value);
extern "C" PaneLayer *FUN_001039d8(void *self, void *src, int flag);
extern "C" PaneItem *FUN_001026b8(void *model, char *name);
extern "C" void FUN_00221260(void *self);
extern "C" char DAT_003096a4[];
extern "C" float DAT_002eff88;
extern "C" char *DAT_002f0c40[];
#define PANE_COUNT 5  /* sub-panes created from the first table */
#define ENTRY_COUNT 9 /* named parts looked up in the second table */

/* Table row: index of the sub-pane to search, the part name, and where the part's result word is stored. */
extern "C" PaneItemDef DAT_002f0ca0[];

/* Constructor of a layout pane: loads its layout file, creates the sub-panes, resolves the named parts
   through the table and clears its selection. */
extern "C" LobbyGoPane *FUN_00220f00(LobbyGoPane *self)
{
    FUN_00102e38(self);
    self->vtable = &DAT_003096a4;
    FUN_00104118(self, "data/menu/lobby/lobbyinpane/golayout.lay", 0);
    FUN_00103540(self, DAT_002eff88);
    for (int i = 0; i < PANE_COUNT; i++) {
        self->layers[i] = FUN_001039d8(self, DAT_002f0c40[i], 0);
    }
    for (int i = 0; i < ENTRY_COUNT; i++) {
        PaneItemDef *entry = &DAT_002f0ca0[i];
        int layer = entry->layer;
        PaneItem *part = FUN_001026b8(self->layers[layer], entry->name);
        self->items[i] = part;
        entry->value = part->unk24;
    }
    self->unk60 = -1;
    self->unk54 = -999;
    self->unk9c = 0;
    FUN_00221260(self);
    return self;
}
