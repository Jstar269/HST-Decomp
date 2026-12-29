/* HSTMATCH module=hstp_trans_main.prx start=0x002b16c0 end=0x002b16e4 symbol=FUN_002b16c0 lang=c99 */
/* Clone of src/eboot/set_short_delta_002a22b4.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_002b16c0 {
    char pad0[0x6];
    short unk6;
    char pad8[0x2];
    short unka;
};
void FUN_002b16c0(struct Unk_002b16c0 *param_1, short param_2)
{
  short old = param_1->unk6;
  short delta = param_2 - old;
  param_1->unk6 = param_2;
  param_1->unka = param_1->unka + delta;
}
