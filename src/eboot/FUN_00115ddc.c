/* HSTMATCH module=EBOOT.BIN start=0x00115ddc end=0x00115e48 symbol=FUN_00115ddc lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/vtable_obj.h"

extern u8 DAT_0030779c;
extern u8 DAT_00307ec0;
extern void FUN_00000a00();
extern u32 * FUN_00100b24();

/* Destructor: steps the vtable down the class chain, runs the base destructor, frees the object when flag > 0. */
VtableObj * FUN_00115ddc(VtableObj *self,short flag)
{
  if (self != (VtableObj *)0x0) {
    self->vtable = &DAT_00307ec0;
    if (self != (VtableObj *)0x0) {
      self->vtable = &DAT_0030779c;
      FUN_00100b24(self,0);
    }
    if (0 < flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
