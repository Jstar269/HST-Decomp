/* HSTMATCH module=EBOOT.BIN start=0x002a22b4 end=0x002a22d8 symbol=FUN_002a22b4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_002a22b4 {
    char pad0[0x6];
    short unk6;
    char pad8[0x2];
    short unka;
};
void FUN_002a22b4(struct Unk_002a22b4 *param_1, short param_2)
{
  short old = param_1->unk6;
  short delta = param_2 - old;
  param_1->unk6 = param_2;
  param_1->unka = param_1->unka + delta;
}
