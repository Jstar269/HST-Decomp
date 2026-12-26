/* HSTMATCH module=hstp_trans_main.prx start=0x00002f68 end=0x00002f84 symbol=FUN_00002f68 lang=c++ */
/* Clone of src/eboot/copy_chars_00002f68.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Copies characters: forwards to memcpy(). */
extern "C" void * FUN_00011090(char *to, const char *from, unsigned int count);

extern "C" void * FUN_00002f68(char *to, const char *from, unsigned int count)
{
    return FUN_00011090(to, from, count);
}
