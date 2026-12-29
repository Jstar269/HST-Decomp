/* HSTMATCH module=hstp_trans_main.prx start=0x002bea40 end=0x002bea6c symbol=FUN_002bea40 lang=c99 */
/* Clone of src/eboot/ratio_guard_002af1bc.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Unk_002bea40 {
    char pad0[0xc];
    int unkc;
    int unk10;
};
float FUN_002bea40(struct Unk_002bea40 *param_1)
{
  float num = (float)param_1->unkc;
  float den = (float)param_1->unk10;
  if (param_1->unk10 == 0) {
    return 0.0f;
  }
  return num / den;
}
