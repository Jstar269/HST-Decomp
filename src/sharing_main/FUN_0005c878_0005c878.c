/* HSTMATCH module=hstp_trans_main.prx start=0x0005c878 end=0x0005c8e0 symbol=FUN_0005c878 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2/v0) corrected by an AI agent: typed the six copied fields and output pointers as float; exact match verified; names and types await human review. */

struct Unk_0005c878 {
    char pad0[0x218];
    float unk218;
    float unk21c;
    float unk220;
    float unk224;
    float unk228;
    float unk22c;
};
void FUN_0005c878(struct Unk_0005c878 *param_1,float *param_2,float *param_3,float *param_4,float *param_5,float *param_6,float *param_7)
{
  if (param_2 != (float *)0x0) {
    *param_2 = param_1->unk218;
  }
  if (param_3 != (float *)0x0) {
    *param_3 = param_1->unk21c;
  }
  if (param_4 != (float *)0x0) {
    *param_4 = param_1->unk220;
  }
  if (param_5 != (float *)0x0) {
    *param_5 = param_1->unk224;
  }
  if (param_6 != (float *)0x0) {
    *param_6 = param_1->unk228;
  }
  if (param_7 != (float *)0x0) {
    *param_7 = param_1->unk22c;
  }
}
