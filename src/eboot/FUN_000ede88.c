/* HSTMATCH module=EBOOT.BIN start=0x000ede88 end=0x000ede98 symbol=FUN_000ede88 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/vec_reserve.h"

/* Drop count elements from the end of the growable array (size only). */
void FUN_000ede88(RawVec *vec,int count)
{
  vec->size = vec->size - count;
}
