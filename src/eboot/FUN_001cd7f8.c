/* HSTMATCH module=EBOOT.BIN start=0x001cd7f8 end=0x001cd804 symbol=FUN_001cd7f8 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): use the panel owner and unk28; exact match verified; names and types await human review. */
#include "hst/panel_data.h"

u32 FUN_001cd7f8(PanelOwner *owner)
{
  return owner->panel->unk28;
}
