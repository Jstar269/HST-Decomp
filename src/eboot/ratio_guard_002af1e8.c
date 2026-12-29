/* HSTMATCH module=EBOOT.BIN start=0x002af1e8 end=0x002af214 symbol=FUN_002af1e8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_002af1e8 {
    char pad0[0x14];
    int unk14;
    int unk18;
};
float FUN_002af1e8(struct Unk_002af1e8 *param_1)
{
  float num = (float)param_1->unk14;
  float den = (float)param_1->unk18;
  if (param_1->unk18 == 0) {
    return 0.0f;
  }
  return num / den;
}
