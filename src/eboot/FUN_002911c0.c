/* HSTMATCH module=EBOOT.BIN start=0x002911c0 end=0x002911cc symbol=FUN_002911c0 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag s64a); corrected by an AI agent (Codex, gpt-6.3-astra): read the unsigned status byte; exact match verified; names and types await human review. */
#include "hst/phase_screen.h"

#include "hst/types.h"

u8 FUN_002911c0(ScreenStatus **self)
{
  return (*self)->unk29;
}
