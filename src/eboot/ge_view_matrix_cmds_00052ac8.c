/* HSTMATCH module=EBOOT.BIN start=0x00052ac8 end=0x00052b4c symbol=FUN_00052ac8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly (lane pilot-hst8-sonnet, claude-sonnet-5-5); exact match verified; names and types await human review. */
/* MATCH-PENDING matching idiom: the pragma and the declaration order (col, row, n) are what the compiler needs to keep the per-iteration index math and register order. */
#pragma opt_strength_reduction off
unsigned int *FUN_00052ac8(unsigned int *list, const unsigned int *matrix)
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
