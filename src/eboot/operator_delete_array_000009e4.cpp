/* HSTMATCH module=EBOOT.BIN start=0x000009e4 end=0x00000a00 symbol=__dla__FPv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* operator delete[](void *): forwards to operator delete. */
void operator delete[](void *block)
{
    operator delete(block);
}
