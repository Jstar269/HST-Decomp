/* HSTMATCH module=hstp_trans_main.prx start=0x00000e9c end=0x00000ec0 symbol=FUN_00000e9c lang=c++ */
/* Clone of src/eboot/call_handler_00000e9c.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

/* Calls the second of the two installed handlers. */
extern "C" ExceptionHandler DAT_0037419c;

extern "C" void FUN_00000e9c()
{
    DAT_0037419c();
}
