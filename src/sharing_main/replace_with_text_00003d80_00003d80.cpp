/* HSTMATCH module=hstp_trans_main.prx start=0x00003d80 end=0x00003de8 symbol=FUN_00003d80 lang=c++ */
/* Clone of src/eboot/replace_with_text_00003d80.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/string_runtime.h"

extern "C" void FUN_00003778(void *text, const char **data, unsigned int *length);
extern "C" void *FUN_00003370(void *self, unsigned int pos, unsigned int count, const char *first, const char *last, EmptyTag tag);

extern "C" void *FUN_00003d80(void *self, unsigned int pos, unsigned int count, void *text)
{
    const char *data;
    unsigned int length;
    EmptyTag tag;

    FUN_00003778(text, &data, &length);
    return FUN_00003370(self, pos, count, data, data + length, tag);
}
