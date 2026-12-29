/* HSTMATCH module=hstp_trans_main.prx start=0x000f3ab0 end=0x000f3b14 symbol=FUN_000f3ab0 lang=c99 */
/* Clone of src/eboot/float_table_lookup_000ee3e8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: the six float constants as one float[6] local (retail frame, lw of the int-typed return); readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

#define TABLE_SIZE 6

/* Object with a table index byte at 0x65. */
typedef struct TableObj {
  char pad0[0x65];
  u8 index;                     /* 0x65 selects the table entry */
} TableObj;

extern float DAT_0037da7c;
extern float DAT_0037da80;
extern float DAT_0037da84;
extern float DAT_0037da88;
extern float DAT_0037da8c;
extern float DAT_0037da90;

/* Returns the bit pattern of the float selected by obj->index from a table of six constants. */
u32 FUN_000f3ab0(TableObj *obj)
{
  float table[TABLE_SIZE];
  table[0] = DAT_0037da7c;
  table[1] = DAT_0037da80;
  table[2] = DAT_0037da84;
  table[3] = DAT_0037da88;
  table[4] = DAT_0037da8c;
  table[5] = DAT_0037da90;
  return *(u32 *)&table[obj->index];
}
