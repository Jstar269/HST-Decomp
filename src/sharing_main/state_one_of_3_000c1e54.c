/* HSTMATCH module=hstp_trans_main.prx start=0x000c1e54 end=0x000c1e90 symbol=FUN_000c1e54 lang=c99 */
/* Clone of src/eboot/state_one_of_3_000be7b4.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_000c1e54 {
    char pad0[0x28];
    int unk28;
};
int FUN_000c1e54(struct Unk_000c1e54 *param_1)
{
  switch (param_1->unk28) {
    case 4:
    case 8:
    case 11:
      return 1;
  }
  return 0;
}
