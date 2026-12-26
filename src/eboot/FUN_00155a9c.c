/* HSTMATCH module=EBOOT.BIN start=0x00155a9c end=0x00155af8 symbol=FUN_00155a9c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s128a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/cmd_base.h"

extern u8 DAT_003083cc;
extern u8 DAT_003085bc;
extern void FUN_00000a00();

/* Deleting destructor of a script command: steps the vtable back to the parent class, frees the object when delete_flag is positive. */
CmdBase * FUN_00155a9c(CmdBase *self,short delete_flag)
{
  if (self != (CmdBase *)0x0) {
    self->vtable = &DAT_003085bc;
    if (self != (CmdBase *)0x0) {
      self->vtable = &DAT_003083cc;
    }
    if (0 < delete_flag) {
      FUN_00000a00(self);
    }
  }
  return self;
}
