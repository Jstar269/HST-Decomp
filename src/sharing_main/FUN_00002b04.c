/* HSTMATCH module=hstp_trans_main.prx start=0x00002b04 end=0x00002b60 symbol=FUN_00002b04 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; exact match verified; names and types await human review. */

extern void FUN_00000a00();
extern void FUN_00004408();

struct Unk_00002b04 {
    char pad0[0x4];
    int unk4;
};
int FUN_00002b04(struct Unk_00002b04 *param_1,short param_2)
{
  if (param_1 != 0) {
    if (param_1->unk4 != 0) {
      FUN_00004408(param_1->unk4);
    }
    if (0 < param_2) {
      FUN_00000a00((int)param_1);
    }
  }
  return (int)param_1;
}
