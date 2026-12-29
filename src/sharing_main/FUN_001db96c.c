/* HSTMATCH module=hstp_trans_main.prx start=0x001db96c end=0x001db978 symbol=FUN_001db96c lang=c99 */
/* Clone of src/eboot/FUN_001cd290.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and unkb0; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

u8 FUN_001db96c(PanelOwner *owner)
{
  return owner->panel->unkb0;
}
