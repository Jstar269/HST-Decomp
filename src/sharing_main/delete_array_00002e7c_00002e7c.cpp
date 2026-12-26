/* HSTMATCH module=hstp_trans_main.prx start=0x00002e7c end=0x00002e98 symbol=FUN_00002e7c lang=c++ */
/* Clone of src/eboot/delete_array_00002e7c.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Gives an array back: self is not used. */
extern "C" void FUN_00002e7c(void *self, void *block)
{
    operator delete[](block);
}
