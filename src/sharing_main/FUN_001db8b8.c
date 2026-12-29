/* HSTMATCH module=hstp_trans_main.prx start=0x001db8b8 end=0x001db8cc symbol=FUN_001db8b8 lang=c99 */
/* Clone of src/eboot/FUN_001cd150.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and its state, and by an AI agent (Claude Code, claude-opus-5-6): read the state through the panel type; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

bool FUN_001db8b8(PanelOwner *owner)
{
  return owner->panel->state == 4;
}
