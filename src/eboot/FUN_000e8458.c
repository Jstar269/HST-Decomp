/* HSTMATCH module=EBOOT.BIN start=0x000e8458 end=0x000e8468 symbol=FUN_000e8458 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/vec_reserve.h"

/* Shrinks a growable array's element count by n. */
void FUN_000e8458(RawVec *vec,int n)
{
  vec->size = vec->size - n;
}
