/* HSTMATCH module=hstp_trans_main.prx start=0x00053504 end=0x00053588 symbol=FUN_00053504 lang=c99 */
/* Clone of src/eboot/ge_world_matrix_cmds_00052a44.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane pilot-hst8-sonnet, claude-sonnet-5-5); exact match verified; names and types await human review. */
/* MATCH-PENDING matching idiom: the pragma and the declaration order (col, row, n) are what the compiler needs to keep the per-iteration index math and register order. */
#pragma opt_strength_reduction off
unsigned int *FUN_00053504(unsigned int *list, const unsigned int *matrix)
{
  int col;
  int row;
  int n = 1;
  list[0] = 0x3a000000;
  for (row = 0; row < 4; row++) {
    for (col = 0; col < 3; col++) {
      list[n++] = matrix[col] >> 8 | 0x3b000000;
    }
    matrix += 4;
  }
  return list + n;
}
