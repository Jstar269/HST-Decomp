/* HSTMATCH module=EBOOT.BIN start=0x00003b80 end=0x00003b9c symbol=FUN_00003b80 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

extern "C" void *FUN_00003b9c(void *a, void *b, EmptyTag tag);

extern "C" void *FUN_00003b80(void *a, void *b)
{
    EmptyTag tag;

    return FUN_00003b9c(a, b, tag);
}
