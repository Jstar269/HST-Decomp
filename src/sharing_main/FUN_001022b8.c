/* HSTMATCH module=hstp_trans_main.prx start=0x001022b8 end=0x00102320 symbol=FUN_001022b8 lang=c99 */
/* Clone of src/eboot/FUN_000fcb7c.c (hstclone.py tag c30) corrected by an AI agent (Codex, gpt-6.3-astra): released the text bank buffer under its ownership flag; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

extern void FUN_00000a00(void *);
extern void FUN_000104e0(int);

TextBank *FUN_001022b8(TextBank *self, short flags)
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
