/* HSTMATCH module=EBOOT.BIN start=0x0025dde8 end=0x0025de54 symbol=FUN_0025dde8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/vtable_obj.h"

extern u8 DAT_00309380;
extern u8 DAT_0030999c;
extern void FUN_00000a00();
extern u32 * FUN_00102ea4();

/* Deleting destructor (short flag): sets the derived vtable, then the base vtable and base destruction; frees self when flag > 0. */
VtableObj * FUN_0025dde8(VtableObj *self,short flag)
{
  if (self != 0) {
    self->vtable = &DAT_0030999c;
    if (self != 0) {
      self->vtable = &DAT_00309380;
      FUN_00102ea4(self,0);
    }
    if (0 < flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
