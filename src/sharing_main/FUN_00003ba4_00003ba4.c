/* HSTMATCH module=hstp_trans_main.prx start=0x00003ba4 end=0x00003bc0 symbol=FUN_00003ba4 lang=c99 */
/* Clone of src/eboot/FUN_00003ba4.c (hstclone.py tag hb4): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef unsigned char u8;
const u32 *FUN_00003ba4(const u32 *a, const u32 *b)
{
    return *b < *a ? b : a;
}
