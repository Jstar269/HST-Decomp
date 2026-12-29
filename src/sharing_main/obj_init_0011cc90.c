/* HSTMATCH module=hstp_trans_main.prx start=0x0011cc90 end=0x0011cde0 symbol=FUN_0011cc90 lang=c99 */
/* Clone of src/eboot/obj_init_00112cc0.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: member offsets written off a base pointer at the embedded object, the address expressions rewritten; readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/progress_digits.h"
extern u8 DAT_002cc260;
extern u8 DAT_0037ffe4;
extern u8 DAT_003b0a68;
extern u8 DAT_003b0fbc;
extern u8 DAT_003b0fc8;
extern u32 FUN_00056cac();
extern u32 * FUN_001016c0();
extern u32 * FUN_00101748();
extern u32 * FUN_001017dc();

/* Constructor: when in_charge is set build the embedded base object, then clear the cell values and flags. */
ProgressDigits * FUN_0011cc90(ProgressDigits *self,short in_charge)
{
  SpriteHost *host;
  int i;

  if (in_charge != 0) {
    host = &self->base;
    self->host = host;
    FUN_001017dc(host);
    FUN_00056cac(host->sub30);
    host->vtable = &DAT_003b0a68;
    host->unk70 = 0;
    host->unk74 = -1;
    host->unk78 = 0x3f800000;
    host->unk7c = 0x3f800000;
    FUN_00056cac(host->sub80);
    host->vtablec0 = &DAT_0037ffe4;
    FUN_00101748(host,&DAT_002cc260);
    FUN_001016c0(host->sub80,&DAT_002cc260);
  }
  self->vtable7c = &DAT_003b0fbc;
  *(u8 **)self->host = &DAT_003b0fc8;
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
