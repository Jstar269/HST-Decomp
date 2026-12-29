/* HSTMATCH module=hstp_trans_main.prx start=0x0006d010 end=0x0006d0b4 symbol=FUN_0006d010 lang=c99 */
/* Mechanical translation of Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): use the node key and insertion result members; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
    char pad00[0xc];
    int key;
} Node;

typedef struct InsertResult {
    Node *node;
    u8 inserted;
} InsertResult;

extern u8 DAT_003772ce;
extern u8 DAT_003772cf;
extern Node *FUN_0006d518();
extern Node *FUN_0006e244();

void FUN_0006d010(InsertResult *result, u32 tree, int *key)
{
  Node *position;
  Node *node;
  u8 left;
  u8 right;
  Node *found;

  position = FUN_0006d518(tree, key, &found, &left, &right);
  if (found == 0 || found->key < *key) {
    node = FUN_0006e244(tree, position, left, right, key);
    result->node = node;
    result->inserted = DAT_003772ce;
  } else {
    result->node = found;
    result->inserted = DAT_003772cf;
  }
}
