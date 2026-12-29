/* HSTMATCH module=EBOOT.BIN start=0x002af1bc end=0x002af1e8 symbol=FUN_002af1bc lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Unk_002af1bc {
    char pad0[0xc];
    int unkc;
    int unk10;
};
float FUN_002af1bc(struct Unk_002af1bc *param_1)
{
  float num = (float)param_1->unkc;
  float den = (float)param_1->unk10;
  if (param_1->unk10 == 0) {
    return 0.0f;
  }
  return num / den;
}
