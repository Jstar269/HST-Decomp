/* HSTMATCH module=EBOOT.BIN start=0x0000371c end=0x0000375c symbol=FUN_0000371c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

/* Sets the length of a text stored in the object itself. */
extern "C" ShortText *FUN_00003004(void *self);

extern "C" void FUN_0000371c(void *self, unsigned int length)
{
    FUN_00003004(self)->length = (unsigned char)length;
}
