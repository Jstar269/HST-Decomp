/* HSTMATCH module=hstp_trans_main.prx start=0x001dbed4 end=0x001dbee0 symbol=FUN_001dbed4 lang=c99 */
/* Clone of src/eboot/FUN_001cd7f8.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and unk28; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

u32 FUN_001dbed4(PanelOwner *owner)
{
  return owner->panel->unk28;
}
