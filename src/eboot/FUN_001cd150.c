/* HSTMATCH module=EBOOT.BIN start=0x001cd150 end=0x001cd164 symbol=FUN_001cd150 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and its state, and by an AI agent (Claude Code, claude-opus-5-6): read the state through the panel type; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

bool FUN_001cd150(PanelOwner *owner)
{
  return owner->panel->state == 4;
}
