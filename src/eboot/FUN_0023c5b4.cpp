/* HSTMATCH module=EBOOT.BIN start=0x0023c5b4 end=0x0023c610 symbol=FUN_0023c5b4 lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a5) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/range_screen.h"

extern "C" {
extern void FUN_0010b6d4(...);
extern void FUN_0023d6b0(...);
}
struct VC_0 { virtual void d0(); virtual void m(int); };

/* Calls virtual slot 1 of the range object with 0, gives it the range (4,7) and continues with the next step. */
extern "C" void FUN_0023c5b4(RangeScreen *self,unsigned int arg)
{
  ((VC_0 *)self->range_obj)->m(0);
  FUN_0010b6d4(self->range_obj,4,7);
  FUN_0023d6b0(self,arg);
}
