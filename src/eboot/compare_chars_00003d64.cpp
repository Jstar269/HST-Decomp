/* HSTMATCH module=EBOOT.BIN start=0x00003d64 end=0x00003d80 symbol=FUN_00003d64 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Compares characters: forwards to memcmp(). */
extern "C" int FUN_0001100c(const char *a, const char *b, unsigned int count);

extern "C" int FUN_00003d64(const char *a, const char *b, unsigned int count)
{
    return FUN_0001100c(a, b, count);
}
