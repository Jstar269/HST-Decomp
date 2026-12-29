/* HSTMATCH module=hstp_trans_main.prx start=0x001709e8 end=0x00170a30 symbol=FUN_001709e8 lang=c99 */
/* Clone of src/eboot/FUN_00164474.c (hstclone.py tag c192707): addresses substituted; a script of an AI agent then typed the members, so the text differs from that source; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern float DAT_003ea814[];

struct Unk_001709e8 {
    char pad0[0x34];
    float unk34;
};
float FUN_001709e8(struct Unk_001709e8 *param_1, int param_2)
{
  unsigned m = param_2 - 1;
  float f = param_1->unk34;

  if ((int)m >= 0 && m < 2)
    f = f * (DAT_003ea814[m] * 0.01f);
  return f;
}
