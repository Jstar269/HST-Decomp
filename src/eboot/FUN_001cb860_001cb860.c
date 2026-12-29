/* HSTMATCH module=EBOOT.BIN start=0x001cb860 end=0x001cb980 symbol=FUN_001cb860 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared text lookup TextGet; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/panel_data.h"

extern char DAT_002ea308[];
void FUN_0018a950(u32 widget, char *name);
TextBank *FUN_0018c9f4(int bank_id);
void FUN_001cd88c(PanelData *panel, int state, int flag);
void FUN_0022977c(void *map, int group, int index);

/* Shows the text for (group, index) from a bank, then resets the panel's selection. */
void FUN_001cb860(PanelOwner *owner, int group, int index, int bank_id)
{
  PanelData *panel = owner->panel;
  TextBank *bank = bank_id < 0 ? panel->bank : FUN_0018c9f4(bank_id);

  panel->unk63 = 0;
  panel->unk64 = 0;
  panel->text = (u8 *)TextGet(bank, group, index);
  panel->unk6c = 0;
  panel->unk70 = 0;
  FUN_0018a950(panel->unk20, DAT_002ea308);
  FUN_001cd88c(panel, 2, 1);
  panel->unk74 = -1;
  panel->unk78 = -1;
  FUN_0022977c(panel->map34, group, index);
}
