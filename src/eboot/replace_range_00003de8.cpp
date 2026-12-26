/* HSTMATCH module=EBOOT.BIN start=0x00003de8 end=0x00003e04 symbol=FUN_00003de8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

extern "C" void *FUN_00003370(void *self, unsigned int pos, unsigned int count, const char *first, const char *last, EmptyTag tag);

extern "C" void *FUN_00003de8(void *self, unsigned int pos, unsigned int count, const char *first, const char *last)
{
    EmptyTag tag;

    return FUN_00003370(self, pos, count, first, last, tag);
}
