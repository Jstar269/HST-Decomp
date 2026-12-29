/* HSTMATCH module=hstp_trans_main.prx start=0x00069048 end=0x00069080 symbol=FUN_00069048 lang=c99 */
/* Clone of src/eboot/indirect_set_00067bf4.c (hstclone.py tag dsn8b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_00069048 {
    char pad0[0xc];
    float unkc;
};
void FUN_00069048(struct Unk_00069048 *param_1, float (*param_2)(float, float, float, int), float param_3)
{
  param_1->unkc = param_2(128.0f, 0.0f, param_3, (int)param_1);
}
