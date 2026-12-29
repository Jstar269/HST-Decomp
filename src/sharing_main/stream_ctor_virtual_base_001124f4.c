/* HSTMATCH module=hstp_trans_main.prx start=0x001124f4 end=0x001125a0 symbol=FUN_001124f4 lang=c99 */
/* Clone of src/eboot/stream_ctor_virtual_base_0010c17c.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the virtual-base constructor argument is the base sub-object pointer plus 0x120 (not this+400), and the vbase back-pointer store is the pointer difference (this+0x70)-*this; exact match verified; readability pass; names and types await human review. */
#include "hst/types.h"
#include "hst/stream_obj.h"

extern u8 DAT_0037ffe4;
extern u8 DAT_003b11d0;
extern u8 DAT_003b11e4;
extern u8 DAT_003b122c;
extern u32 * FUN_00109698();
extern u32 * FUN_001096ac();
extern void FUN_00111414();
extern void FUN_0011262c();

/* Constructs the stream; the virtual base is built first when with_base is nonzero. */
StreamObj * FUN_001124f4(StreamObj *self,short with_base)
{
  StreamBase *base;
  
  if (with_base != 0) {
    base = &self->base;
    self->vbase = base;
    FUN_001096ac(base,&DAT_0037ffe4);
    base->vtable = &DAT_003b122c;
    FUN_00109698(base->member120);
    FUN_00111414(base);
  }
  self->vtable = &DAT_003b11d0;
  self->vbase->vtable = &DAT_003b11e4;
  self->vbase->derived_offset = (int)&self->base - (int)self->vbase;
  self->unk08 = 0;
  self->unk0c = 0;
  self->unk6c = 0;
  self->unk6d = 0;
  FUN_0011262c(self);
  return self;
}
