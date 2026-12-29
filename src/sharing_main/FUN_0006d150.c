/* HSTMATCH module=hstp_trans_main.prx start=0x0006d150 end=0x0006d1f4 symbol=FUN_0006d150 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2); corrected by an AI agent (Codex, gpt-6.3-astra): type the insertion result and signed node key; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
  char pad00[0xc];
  int key;
} Node;

typedef struct {
  Node *node;
  u8 inserted;
} InsertResult;

extern u8 DAT_003772cc;
extern u8 DAT_003772cd;
extern Node *FUN_0006d4bc(void *, int *, Node **, u8 *, u8 *);
extern Node *FUN_0006e748(void *, Node *, u8, u8, int *);

void FUN_0006d150(InsertResult *result, void *tree, int *key)
{
  Node *parent;
  Node *node;
  u8 a;
  u8 b;
  Node *found;

  parent = FUN_0006d4bc(tree, key, &found, &a, &b);
  if (found == 0 || found->key < *key) {
    node = FUN_0006e748(tree, parent, a, b, key);
    result->node = node;
    result->inserted = DAT_003772cc;
  } else {
    result->node = found;
    result->inserted = DAT_003772cd;
  }
}
