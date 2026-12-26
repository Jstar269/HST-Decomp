/* HSTMATCH module=hstp_trans_main.prx start=0x0000375c end=0x00003778 symbol=FUN_0000375c lang=c++ */
/* Clone of src/eboot/move_chars_0000375c.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Moves characters: forwards to memmove(). */
extern "C" void * FUN_000111c0(char *to, const char *from, unsigned int count);

extern "C" void * FUN_0000375c(char *to, const char *from, unsigned int count)
{
    return FUN_000111c0(to, from, count);
}
