/* HSTMATCH module=EBOOT.BIN start=0x0018cb28 end=0x0018cb38 symbol=FUN_0018cb28 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag u1ge) corrected by an AI agent (Codex, gpt-6.3-astra): cleared the text bank ownership byte and loaded word; exact match verified; names and types await human review. */
#include "hst/text_bank_lookup.h"

TextBank *FUN_0018cb28(TextBank *self)
{
  self->ownsBuffer = 0;
  self->loaded = 0;
  return self;
}
