/* HSTMATCH module=EBOOT.BIN start=0x00003900 end=0x0000391c symbol=FUN_00003900 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Gives a block back: self and the count are not used. */
extern "C" void FUN_00003900(void *self, void *block, unsigned int count)
{
    operator delete(block);
}
