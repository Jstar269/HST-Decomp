/* HSTMATCH module=hstp_trans_main.prx start=0x002773c8 end=0x002773d4 symbol=FUN_002773c8 lang=c99 */
/* Clone of src/eboot/FUN_002664c0.c (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */

extern void FUN_0005ffd8();

struct Unk_002773c8 {
    char pad0[0x70];
    int *unk70;
};
void FUN_002773c8(struct Unk_002773c8 *param_1)
{
  FUN_0005ffd8(param_1->unk70,0);
}
