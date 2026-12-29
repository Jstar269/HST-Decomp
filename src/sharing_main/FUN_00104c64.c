/* HSTMATCH module=hstp_trans_main.prx start=0x00104c64 end=0x00104c88 symbol=FUN_00104c64 lang=c99 */
/* Clone of src/eboot/FUN_000ff3cc.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: readability pass (names, structs, constants); exact match verified; names and types await human review. */
#include "hst/types.h"

#define KEY_MIN_SIZE 0x14       /* smallest block that holds the keyed word */
#define KEY_NONE 0xffffffff     /* returned when the block is too small */
#define KEY_XOR_WORD8 0x3456ff33

typedef struct KeyBlock {
  char pad0[8];
  u32 word8; /* 0x8 */
} KeyBlock;

/* Returns the scrambled key word of a block, or KEY_NONE if the block is shorter than KEY_MIN_SIZE. */
u32 FUN_00104c64(KeyBlock *block,u32 size)
{
  int key;
  
  key = KEY_NONE;
  if (size >= KEY_MIN_SIZE) {
    key = block->word8 ^ KEY_XOR_WORD8;
  }
  return key;
}
