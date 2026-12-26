/* HSTMATCH module=EBOOT.BIN start=0x0000391c end=0x00003938 symbol=FUN_0000391c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Copies a range of characters: forwards to the function that does it with memmove(). */
extern "C" char * FUN_00003938(const char *first, const char *last, char *out);

extern "C" char * FUN_0000391c(const char *first, const char *last, char *out)
{
    return FUN_00003938(first, last, out);
}
