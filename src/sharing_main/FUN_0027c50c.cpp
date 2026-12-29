/* HSTMATCH module=hstp_trans_main.prx start=0x0027c50c end=0x0027c5f0 symbol=FUN_0027c50c lang=c++ data=0x003a6d70 */
/* Clone of src/eboot/FUN_0026b590.cpp (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the pane and widget types come from their shared headers, and the pane is passed to its base constructor; exact match verified; names and types await human review. Data: its string literals (5 strings, 0x003a6d70-0x003a6dca) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/sharing_screen.h"
#include "hst/inp_panes.h"

extern "C" {
extern const char DAT_003b264c[];
extern const char DAT_003b2e5c[];
extern PaneItem *FUN_00108124(SharingWidget *page, const char *name);
extern void FUN_0010873c(SharingPane *self);
extern SharingWidget *FUN_00109304(SharingPane *self, const char *name, int n);
extern void FUN_00109a44(SharingPane *self, const char *file, int rows);
extern void FUN_0027c6a0(SharingPane *pane, int state);
}

/* Constructor of the sharing layout pane: loads the layout, looks up its two pages and the key part, then enters state 0. */
extern "C" SharingPane *FUN_0027c50c(SharingPane *self)
{
  FUN_0010873c(self);
  self->vtable = DAT_003b264c;
  self->unk54 = 0;
  self->unk55 = 0;
  self->key = 0;
  self->vtable = DAT_003b2e5c;
  FUN_00109a44(self, "data/menu/gamesharing/gamehsareing1layout.lay", 0);
  self->page1 = FUN_00109304(self, "sharing1", 0);
  self->page2 = FUN_00109304(self, "sharing2", 0);
  self->key = (SharingWidget *)FUN_00108124(self->page1, "key040")->unk20;
  PaneItem *item = FUN_00108124(self->page2, "assign010");
  item->unk24 = item->unk28 + 1;
  self->unk68 = 0;
  FUN_0027c6a0(self, 0);
  ((SharingPaneMethods *)self)->v7();
  return self;
}
