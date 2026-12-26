/* HSTMATCH module=hstp_trans_main.prx start=0x00000ec0 end=0x00000ee4 symbol=FUN_00000ec0 lang=c++ */
/* Clone of src/eboot/call_handler_00000ec0.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

/* Calls the first of the two installed handlers. */
extern "C" ExceptionHandler DAT_00374198;

extern "C" void FUN_00000ec0()
{
    DAT_00374198();
}
