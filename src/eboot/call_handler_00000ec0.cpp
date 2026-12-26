/* HSTMATCH module=EBOOT.BIN start=0x00000ec0 end=0x00000ee4 symbol=FUN_00000ec0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

/* Calls the first of the two installed handlers. */
extern "C" ExceptionHandler DAT_002ced08;

extern "C" void FUN_00000ec0()
{
    DAT_002ced08();
}
