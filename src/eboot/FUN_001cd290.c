/* HSTMATCH module=EBOOT.BIN start=0x001cd290 end=0x001cd29c symbol=FUN_001cd290 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and unkb0; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

u8 FUN_001cd290(PanelOwner *owner)
{
  return owner->panel->unkb0;
}
