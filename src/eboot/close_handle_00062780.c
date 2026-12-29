/* HSTMATCH module=EBOOT.BIN start=0x00062780 end=0x000627bc symbol=FUN_00062780 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern void FUN_0007265c(int);

struct Unk_00062780 {
    char pad0[0x4];
    int unk4;
};
void FUN_00062780(struct Unk_00062780 *param_1)
{
  if (param_1->unk4 >= 0) {
    FUN_0007265c(param_1->unk4);
    param_1->unk4 = -1;
  }
}
