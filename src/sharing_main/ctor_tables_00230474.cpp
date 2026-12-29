/* HSTMATCH module=hstp_trans_main.prx start=0x00230474 end=0x00230588 symbol=FUN_00230474 lang=c++ data=0x003990e0 */
/* Clone of src/eboot/ctor_tables_00220f00.cpp (hstclone.py tag ds1011s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x003990e0-0x00399109) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_0010873c(void *self);
extern "C" void FUN_00109a44(void *self, char *name, int flag);
extern "C" void FUN_00108e6c(void *self, float value);
extern "C" PaneLayer *FUN_00109304(void *self, void *src, int flag);
extern "C" PaneItem *FUN_00108124(void *model, char *name);
extern "C" void FUN_002307d4(void *self);
extern "C" char DAT_003b2970[];
extern "C" float DAT_00398354;
extern "C" char *DAT_0039900c[];
#define PANE_COUNT 5  /* sub-panes created from the first table */
#define ENTRY_COUNT 9 /* named parts looked up in the second table */

/* Table row: index of the sub-pane to search, the part name, and where the part's result word is stored. */
extern "C" PaneItemDef DAT_0039906c[];

/* Constructor of a layout pane: loads its layout file, creates the sub-panes, resolves the named parts
   through the table and clears its selection. */
extern "C" LobbyGoPane *FUN_00230474(LobbyGoPane *self)
{
    FUN_0010873c(self);
    self->vtable = &DAT_003b2970;
    FUN_00109a44(self, "data/menu/lobby/lobbyinpane/golayout.lay", 0);
    FUN_00108e6c(self, DAT_00398354);
    for (int i = 0; i < PANE_COUNT; i++) {
        self->layers[i] = FUN_00109304(self, DAT_0039900c[i], 0);
    }
    for (int i = 0; i < ENTRY_COUNT; i++) {
        PaneItemDef *entry = &DAT_0039906c[i];
        int layer = entry->layer;
        PaneItem *part = FUN_00108124(self->layers[layer], entry->name);
        self->items[i] = part;
        entry->value = part->unk24;
    }
    self->unk60 = -1;
    self->unk54 = -999;
    self->unk9c = 0;
    FUN_002307d4(self);
    return self;
}
