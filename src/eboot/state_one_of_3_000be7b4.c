/* HSTMATCH module=EBOOT.BIN start=0x000be7b4 end=0x000be7f0 symbol=FUN_000be7b4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_000be7b4 {
    char pad0[0x28];
    int unk28;
};
int FUN_000be7b4(struct Unk_000be7b4 *param_1)
{
  switch (param_1->unk28) {
    case 4:
    case 8:
    case 11:
      return 1;
  }
  return 0;
}
