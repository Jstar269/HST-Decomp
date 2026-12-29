/* HSTMATCH module=hstp_trans_main.prx start=0x000663b8 end=0x00066400 symbol=FUN_000663b8 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): type the search result node and embedded end sentinel; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct LookupNode {
  char pad00[0x10];
  u32 value;
} LookupNode;

typedef struct LookupOwner {
  char pad00[0x10];
  u32 tree;
  LookupNode end;
} LookupOwner;

extern void FUN_000670b4(LookupNode **, u32 *, u32 *);

u32 FUN_000663b8(LookupOwner *self, u32 key)
{
  u32 value;
  LookupNode *result[2];
  u32 searchKey;

  searchKey = key;
  FUN_000670b4(result, &self->tree, &searchKey);
  if (result[0] != &self->end) {
    value = result[0]->value;
  } else {
    value = 0xffffffff;
  }
  return value;
}
