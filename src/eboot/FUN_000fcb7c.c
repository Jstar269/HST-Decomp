/* HSTMATCH module=EBOOT.BIN start=0x000fcb7c end=0x000fcbe4 symbol=FUN_000fcb7c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag q3) corrected by an AI agent (Codex, gpt-6.3-astra): released the text bank buffer under its ownership flag; exact match verified; names and types await human review. */
#include "hst/text_bank_lookup.h"

extern void FUN_00000a00(void *);
extern void FUN_000104e0(int);

TextBank *FUN_000fcb7c(TextBank *self, short flags)
{
  if (self != 0) {
    if (self->ownsBuffer && self->loaded != 0) {
      FUN_000104e0(self->loaded);
    }
    if (flags > 0) {
      FUN_00000a00(self);
    }
  }
  return self;
}
