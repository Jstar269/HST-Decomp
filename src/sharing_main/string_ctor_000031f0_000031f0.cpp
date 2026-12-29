/* HSTMATCH module=hstp_trans_main.prx start=0x000031f0 end=0x00003268 symbol=FUN_000031f0 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/string_ctor_000031f0.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the string and the iterator tag of the range have the shared types of hst/short_string.h; exact match verified; names and types await human review. */
/* Library string from a C text: sets the empty string up, makes room for the length and copies the characters. */
#include "hst/short_string.h"

extern "C" {
void FUN_0000300c(ShortString *self);
void FUN_00002fc0(ShortString *self);
int FUN_000041d0(const char *text); /* length of a text */
}

extern "C" ShortString *FUN_000031f0(ShortString *self, const char *text)
{
    FUN_0000300c(self);
    FUN_00002fc0(self);
    int length = FUN_000041d0(text);
    FUN_00003ed4(self, length);
    FUN_00003370(self, 0, 0, text, text + length, ForwardTag());
    return self;
}
