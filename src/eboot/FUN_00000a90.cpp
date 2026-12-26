/* HSTMATCH module=EBOOT.BIN start=0x00000a90 end=0x00000aac symbol=FUN_00000a90 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Forwards to the allocator that throws when no memory is left. */
extern "C" void * FUN_00000bcc(unsigned int size);

extern "C" void * FUN_00000a90(unsigned int size)
{
    return FUN_00000bcc(size);
}
