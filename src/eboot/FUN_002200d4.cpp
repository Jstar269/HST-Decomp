/* HSTMATCH module=EBOOT.BIN start=0x002200d4 end=0x002201d4 symbol=FUN_002200d4 lang=c++ data=0x002f0b54 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the pane members; corrected by an AI agent (Claude Code, claude-opus-5-6): use PaneList members and index both tables in plain loops; exact match verified; names and types await human review. Data: its string literals (1 strings, 0x002f0b54-0x002f0b7c) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */

#include "hst/inp_panes.h"

extern "C" void FUN_00102e38(void *self);
extern "C" void FUN_00104118(void *self, const char *name, int flag);
extern "C" void FUN_00103540(void *self, float value);
extern "C" void FUN_001037c8(void *self, int mode);
extern "C" PaneLayer *FUN_001039d8(void *self, void *src, int flag);
extern "C" PaneItem *FUN_001026b8(PaneLayer *model, const char *name);
extern "C" void FUN_00220338(void *self);
extern "C" char DAT_003096e4[];
extern "C" void *DAT_002f0b14[];
/* Table row: index of the source object to search, the name to look up, and where the result word is stored. */
extern "C" PaneItemDef DAT_002f0b28[3];
#define ENTRY_COUNT 3 /* rows in the lookup table */

/* Constructor of a layout pane: loads its layout file, resolves the named parts through the table and
   leaves the timer idle. */
extern "C" void *FUN_002200d4(LobbyAddPane *self)
{
    FUN_00102e38(self);
    self->base.vtbl = &DAT_003096e4;
    self->unk70 = 0;
    FUN_00104118(self, "data/menu/lobby/lobby_add/addlayout.lay", 0);
    FUN_00103540(self, 1110.0f);
    FUN_001037c8(self, 18);
    int i;
    for (i = 0; i < 1; i++) {
        self->layers[i] = FUN_001039d8(self, DAT_002f0b14[i], 0);
    }
    for (i = 0; i < ENTRY_COUNT; i++) {
        PaneItemDef *def = &DAT_002f0b28[i];
        PaneItem *item = FUN_001026b8(self->layers[def->layer], def->name);
        self->items[i] = item;
        def->value = item->unk24;
    }
    self->timer = -1; /* timer: idle */
    self->unk74 = 0;
    FUN_00220338(self);
    return self;
}
