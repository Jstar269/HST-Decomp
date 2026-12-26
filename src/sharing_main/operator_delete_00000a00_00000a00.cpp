/* HSTMATCH module=hstp_trans_main.prx start=0x00000a00 end=0x00000a3c symbol=__dl__FPv lang=c++ */
/* Clone of src/eboot/operator_delete_00000a00.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* operator delete(void *): passes the block to free(). The empty exception specification makes the compiler add the
   landing pad with the call of __unexpected. */
extern "C" void FUN_000104e0(void *block);

void operator delete(void *block) throw()
{
    FUN_000104e0(block);
}
