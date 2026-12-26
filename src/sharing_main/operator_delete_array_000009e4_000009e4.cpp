/* HSTMATCH module=hstp_trans_main.prx start=0x000009e4 end=0x00000a00 symbol=__dla__FPv lang=c++ */
/* Clone of src/eboot/operator_delete_array_000009e4.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* operator delete[](void *): forwards to operator delete. */
void operator delete[](void *block)
{
    operator delete(block);
}
