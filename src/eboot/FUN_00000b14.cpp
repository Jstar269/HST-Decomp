/* HSTMATCH module=EBOOT.BIN start=0x00000b14 end=0x00000b30 symbol=FUN_00000b14 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Forwards to the allocator that returns 0 instead of throwing. */
extern "C" void * FUN_00000b30(unsigned int size);

extern "C" void * FUN_00000b14(unsigned int size)
{
    return FUN_00000b30(size);
}
