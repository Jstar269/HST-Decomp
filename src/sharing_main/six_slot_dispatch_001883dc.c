/* HSTMATCH module=hstp_trans_main.prx start=0x001883dc end=0x00188458 symbol=FUN_001883dc lang=c99 */
/* Clone of src/eboot/six_slot_dispatch_0017bce8.c (hstclone.py tag fm2od3): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (constant-trip i*4 loop keeps its multiplies via pragmas); exact match verified; names and types await human review. */
#pragma opt_strength_reduction off
#pragma opt_unroll_loops off

extern void FUN_00058090();

void FUN_001883dc(int param_1,int param_2)
{
  int t = *(int *)(*(int *)(*(int *)(param_1 + 8) + param_2 * 4) + 0x68);
  if (t != 0) {
    for (int i = 0; i < 6; i++) {
      FUN_00058090(t, i, *(int *)(*(int *)(param_1 + 0x14) + i * 4), 0);
    }
  }
}
