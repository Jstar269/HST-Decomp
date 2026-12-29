/* HSTMATCH module=EBOOT.BIN start=0x0026b590 end=0x0026b674 symbol=FUN_0026b590 lang=c++ data=0x002fe0d4 */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: readability pass (names, structs, constants); corrected by an AI agent (Claude Code, claude-opus-5-6): the pane and widget types come from their shared headers, and the pane is passed to its base constructor; exact match verified; names and types await human review. Data: its string literals (5 strings, 0x002fe0d4-0x002fe12e) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/sharing_screen.h"
#include "hst/inp_panes.h"

extern "C" {
extern const char DAT_00309380[];
extern const char DAT_00309b74[];
extern PaneItem *FUN_001026b8(SharingWidget *page, const char *name);
extern void FUN_00102e38(SharingPane *self);
extern SharingWidget *FUN_001039d8(SharingPane *self, const char *name, int n);
extern void FUN_00104118(SharingPane *self, const char *file, int rows);
extern void FUN_0026b724(SharingPane *pane, int state);
}

/* Constructor of the sharing layout pane: loads the layout, looks up its two pages and the key part, then enters state 0. */
extern "C" SharingPane *FUN_0026b590(SharingPane *self)
{
  FUN_00102e38(self);
  self->vtable = DAT_00309380;
  self->unk54 = 0;
  self->unk55 = 0;
  self->key = 0;
  self->vtable = DAT_00309b74;
  FUN_00104118(self, "data/menu/gamesharing/gamehsareing1layout.lay", 0);
  self->page1 = FUN_001039d8(self, "sharing1", 0);
  self->page2 = FUN_001039d8(self, "sharing2", 0);
  self->key = (SharingWidget *)FUN_001026b8(self->page1, "key040")->unk20;
  PaneItem *item = FUN_001026b8(self->page2, "assign010");
  item->unk24 = item->unk28 + 1;
  self->unk68 = 0;
  FUN_0026b724(self, 0);
  ((SharingPaneMethods *)self)->v7();
  return self;
}
