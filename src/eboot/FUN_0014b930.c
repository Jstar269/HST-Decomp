/* HSTMATCH module=EBOOT.BIN start=0x0014b930 end=0x0014b940 symbol=FUN_0014b930 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/vec_reserve.h"

/* Drop the last `count` elements from the size. */
void FUN_0014b930(RawVec *vec,int count)
{
  vec->size = vec->size - count;
}
