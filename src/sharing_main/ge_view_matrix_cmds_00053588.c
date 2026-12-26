/* HSTMATCH module=hstp_trans_main.prx start=0x00053588 end=0x0005360c symbol=FUN_00053588 lang=c99 */
/* Clone of src/eboot/ge_view_matrix_cmds_00052ac8.c (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane pilot-hst8-sonnet, claude-sonnet-5-5); exact match verified; names and types await human review. */
/* MATCH-PENDING matching idiom: the pragma and the declaration order (col, row, n) are what the compiler needs to keep the per-iteration index math and register order. */
#pragma opt_strength_reduction off
unsigned int *FUN_00053588(unsigned int *list, const unsigned int *matrix)
{
  int col;
  int row;
  int n = 1;
  list[0] = 0x40000000;
  for (row = 0; row < 3; row++) {
    for (col = 0; col < 3; col++) {
      list[n++] = matrix[col] >> 8 | 0x41000000;
    }
    matrix += 4;
  }
  return list + n;
}
