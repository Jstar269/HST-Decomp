/* HSTMATCH module=EBOOT.BIN start=0x00000e9c end=0x00000ec0 symbol=FUN_00000e9c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

/* Calls the second of the two installed handlers. */
extern "C" ExceptionHandler DAT_002ced0c;

extern "C" void FUN_00000e9c()
{
    DAT_002ced0c();
}
