/* HSTMATCH module=hstp_trans_main.prx start=0x00000a90 end=0x00000aac symbol=FUN_00000a90 lang=c++ */
/* Clone of src/eboot/FUN_00000a90.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Forwards to the allocator that throws when no memory is left. */
extern "C" void * FUN_00000bcc(unsigned int size);

extern "C" void * FUN_00000a90(unsigned int size)
{
    return FUN_00000bcc(size);
}
