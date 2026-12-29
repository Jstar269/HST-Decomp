/* HSTMATCH module=EBOOT.BIN start=0x00112cc0 end=0x00112e10 symbol=FUN_00112cc0 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: member offsets written off a base pointer at the embedded object, the address expressions rewritten; readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/progress_digits.h"
extern u8 DAT_002bc410;
extern u8 DAT_002d9210;
extern u8 DAT_0030779c;
extern u8 DAT_00307cf0;
extern u8 DAT_00307cfc;
extern u32 FUN_00056098();
extern u32 * FUN_000fbf84();
extern u32 * FUN_000fc00c();
extern u32 * FUN_000fc0a0();

/* Constructor: when in_charge is set build the embedded base object, then clear the cell values and flags. */
ProgressDigits * FUN_00112cc0(ProgressDigits *self,short in_charge)
{
  SpriteHost *host;
  int i;

  if (in_charge != 0) {
    host = &self->base;
    self->host = host;
    FUN_000fc0a0(host);
    FUN_00056098(host->sub30);
    host->vtable = &DAT_0030779c;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056098(host->sub80);
    host->vtablec0 = &DAT_002d9210;
    FUN_000fc00c(host,&DAT_002bc410);
    FUN_000fbf84(host->sub80,&DAT_002bc410);
  }
  self->vtable7c = &DAT_00307cf0;
  *(u8 **)self->host = &DAT_00307cfc;
  self->host->unkd0 = (int)&self->base - (int)self->host;
  self->first = 0;
  self->stride = 0;
  self->count = 0;
  for (i = 0; i < PROGRESS_DIGITS_MAX; i++) {
    self->values[i] = PROGRESS_DIGIT_UNSET;
    self->unk4c[i] = 1;
    self->unk5b[i] = 0;
    self->unk6a[i] = 0;
  }
  return self;
}
