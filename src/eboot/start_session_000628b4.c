/* HSTMATCH module=EBOOT.BIN start=0x000628b4 end=0x000628e4 symbol=FUN_000628b4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern int FUN_000760bc(int, int, int, int);

struct Unk_000628b4 {
    char pad0[0x4];
    int unk4;
};
int FUN_000628b4(struct Unk_000628b4 *param_1, int param_2, int param_3)
{
  if (param_1->unk4 < 0) {
    return -1;
  }
  return FUN_000760bc(param_1->unk4, param_2, param_3, 0);
}
