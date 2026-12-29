/* HSTMATCH module=hstp_trans_main.prx start=0x0008a144 end=0x0008a19c symbol=FUN_0008a144 lang=c99 */
/* Clone of src/eboot/FUN_000889ec.c (hstclone.py tag u1r1s): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a3) corrected by an AI agent: kept the four ordered case comparisons in one result-setting switch; exact match verified; names and types await human review. */
extern unsigned char DAT_003e19f8;
struct Unk_0008a144 {
    char pad0[0x3c];
    int unk3c;
};
int FUN_0008a144(struct Unk_0008a144 *self) {
  int result = 0;
  if (DAT_003e19f8 == 0) {
    switch (self->unk3c) {
      case 4:
      case 5:
      case 6:
      case 7:
        result = 1;
        break;
    }
  }
  return result;
}
