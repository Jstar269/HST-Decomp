/* HSTMATCH module=EBOOT.BIN start=0x00231390 end=0x002313c8 symbol=FUN_00231390 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/vcall_holder.h"

extern "C" void FUN_00231390(VCallHolder *self)
{
  switch (self->state) {
  case 0:
    self->target->m3();
    break;
  }
}
