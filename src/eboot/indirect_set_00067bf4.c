/* HSTMATCH module=EBOOT.BIN start=0x00067bf4 end=0x00067c2c symbol=FUN_00067bf4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Unk_00067bf4 {
    char pad0[0xc];
    float unkc;
};
void FUN_00067bf4(struct Unk_00067bf4 *param_1, float (*param_2)(float, float, float, int), float param_3)
{
  param_1->unkc = param_2(128.0f, 0.0f, param_3, (int)param_1);
}
