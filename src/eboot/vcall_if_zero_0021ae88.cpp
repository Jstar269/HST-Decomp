/* HSTMATCH module=EBOOT.BIN start=0x0021ae88 end=0x0021aec0 symbol=FUN_0021ae88 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/vcall_holder.h"

extern "C" void FUN_0021ae88(VCallHolder *self)
{
  switch (self->state) {
  case 0:
    self->target->m3();
    break;
  }
}
