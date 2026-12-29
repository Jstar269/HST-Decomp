/* HSTMATCH module=hstp_trans_main.prx start=0x001da030 end=0x001da150 symbol=FUN_001da030 lang=c99 */
/* Clone of src/eboot/FUN_001cb860_001cb860.c (hstclone.py tag u4r4s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1); corrected by an AI agent (Claude Code, claude-opus-5-6): the shared text lookup TextGet; exact match verified; names and types await human review. */
#include "hst/types.h"
#define HST_TEXT_BANK_SHARING
#include "hst/panel_data.h"

extern char DAT_00391ff0[];
void FUN_0019709c(u32 widget, char *name);
TextBank *FUN_001991d4(int bank_id);
void FUN_001dbf68(PanelData *panel, int state, int flag);
void FUN_00238cf0(void *map, int group, int index);

/* Shows the text for (group, index) from a bank, then resets the panel's selection. */
void FUN_001da030(PanelOwner *owner, int group, int index, int bank_id)
{
  PanelData *panel = owner->panel;
  TextBank *bank = bank_id < 0 ? panel->bank : FUN_001991d4(bank_id);

  panel->unk63 = 0;
  panel->unk64 = 0;
  panel->text = (u8 *)TextGet(bank, group, index);
  panel->unk6c = 0;
  panel->unk70 = 0;
  FUN_0019709c(panel->unk20, DAT_00391ff0);
  FUN_001dbf68(panel, 2, 1);
  panel->unk74 = -1;
  panel->unk78 = -1;
  FUN_00238cf0(panel->map34, group, index);
}
