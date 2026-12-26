/* HSTMATCH module=EBOOT.BIN start=0x00000a00 end=0x00000a3c symbol=__dl__FPv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* operator delete(void *): passes the block to free(). The empty exception specification makes the compiler add the
   landing pad with the call of __unexpected. */
extern "C" void FUN_000104e0(void *block);

void operator delete(void *block) throw()
{
    FUN_000104e0(block);
}
