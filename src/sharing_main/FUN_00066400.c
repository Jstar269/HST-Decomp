/* HSTMATCH module=hstp_trans_main.prx start=0x00066400 end=0x00066448 symbol=FUN_00066400 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): type the tree search result and end sentinel; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
    char pad00[0x10];
    u32 value;
} Node;

typedef struct Tree {
    Node *root;
    Node sentinel;
} Tree;

typedef struct Owner {
    char pad00[0x20];
    Tree tree;
} Owner;

extern void FUN_000670b4(Node **, Tree *, u32 *);

u32 FUN_00066400(Owner *self, u32 key)
{
  u32 value;
  Node *result[2];
  u32 searchKey;

  searchKey = key;
  FUN_000670b4(result, &self->tree, &searchKey);
  if (result[0] != &self->tree.sentinel) {
    value = result[0]->value;
  } else {
    value = 0xffffffff;
  }
  return value;
}
