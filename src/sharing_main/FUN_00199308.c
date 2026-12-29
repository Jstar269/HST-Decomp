/* HSTMATCH module=hstp_trans_main.prx start=0x00199308 end=0x00199318 symbol=FUN_00199308 lang=c99 */
/* Clone of src/eboot/FUN_0018cb28.c (hstclone.py tag u1r1s) corrected by an AI agent (Codex, gpt-6.3-astra): cleared the text bank ownership byte and loaded word; exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"

TextBank *FUN_00199308(TextBank *self)
{
  self->ownsBuffer = 0;
  self->loaded = 0;
  return self;
}
