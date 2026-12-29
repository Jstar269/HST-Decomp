/* HSTMATCH module=hstp_trans_main.prx start=0x002bea6c end=0x002bea98 symbol=FUN_002bea6c lang=c99 */
/* Clone of src/eboot/ratio_guard_002af1e8.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_002bea6c {
    char pad0[0x14];
    int unk14;
    int unk18;
};
float FUN_002bea6c(struct Unk_002bea6c *param_1)
{
  float num = (float)param_1->unk14;
  float den = (float)param_1->unk18;
  if (param_1->unk18 == 0) {
    return 0.0f;
  }
  return num / den;
}
