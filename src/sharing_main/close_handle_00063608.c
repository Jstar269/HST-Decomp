/* HSTMATCH module=hstp_trans_main.prx start=0x00063608 end=0x00063644 symbol=FUN_00063608 lang=c99 */
/* Clone of src/eboot/close_handle_00062780.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern void FUN_00073e1c(int);

struct Unk_00063608 {
    char pad0[0x4];
    int unk4;
};
void FUN_00063608(struct Unk_00063608 *param_1)
{
  if (param_1->unk4 >= 0) {
    FUN_00073e1c(param_1->unk4);
    param_1->unk4 = -1;
  }
}
