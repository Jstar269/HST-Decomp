/* HSTMATCH module=EBOOT.BIN start=0x002af920 end=0x002afa48 symbol=FUN_002af920 lang=c99 */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): typed block set, global data and element, the state test as two comparisons; exact match verified; names and types await human review. */
#include "hst/types.h"

#define BLOCK_COUNT 640   /* state bytes per block kind */
#define BLOCK_KINDS 3

/* Per-block state bytes for the three block kinds (kind 1 first). */
typedef struct BlockSet {
  char pad000[0x84c];
  u8 state[BLOCK_KINDS][BLOCK_COUNT];  /* 0x84c */
} BlockSet;

typedef struct GlobalBlocks {
    char pad00[0x80];
    BlockSet blocks;
} GlobalBlocks;

typedef struct Element {
    char pad00[0x5e];
    short weight;
    signed char flag;
} Element;

struct ElemGroup;
extern struct ElemGroup *DAT_00338b08;
extern GlobalBlocks *DAT_003415a8;
extern Element *FUN_000d8c24(struct ElemGroup *, int, int);

/* Sum the weight of every block whose state is 4 or 5, over the three kinds; uses the global set when none is given. */
int FUN_002af920(BlockSet *blocks)
{
  int sum = 0;
  BlockSet *set = blocks;
  const u8 *state;
  int i;

  if (blocks == 0)
    set = &DAT_003415a8->blocks;
  state = set->state[0];
  for (i = 0; i < BLOCK_COUNT; i++, state++) {
    if (*state == 4 || *state == 5)
      sum += FUN_000d8c24(DAT_00338b08, 1, i)->weight;
  }
  state = set->state[1];
  for (i = 0; i < BLOCK_COUNT; i++, state++) {
    if (*state == 4 || *state == 5)
      sum += FUN_000d8c24(DAT_00338b08, 2, i)->weight;
  }
  state = set->state[2];
  for (i = 0; i < BLOCK_COUNT; i++, state++) {
    if (*state == 4 || *state == 5)
      sum += FUN_000d8c24(DAT_00338b08, 3, i)->weight;
  }
  return sum;
}
