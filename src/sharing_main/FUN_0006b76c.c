/* HSTMATCH module=hstp_trans_main.prx start=0x0006b76c end=0x0006b7b8 symbol=FUN_0006b76c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag sh2) corrected by an AI agent (Codex, gpt-6.3-astra): looked up an object in the resource tree and checked its end sentinel; exact match verified; names and types await human review. */
#include "hst/tree_map.h"

typedef struct {
  TreeMap assets;
  char buffer[0xc];
  TreeMap objects;
} ResourceManager;

extern ResourceManager *DAT_003daf68;
extern void FUN_0006c7e8(TreeNode **, TreeMap *, const int *);

u32 FUN_0006b76c(int id)
{
  u32 value;
  TreeNode *node;
  int key;

  key = id;
  FUN_0006c7e8(&node, &DAT_003daf68->objects, &key);
  if (node == (TreeNode *)&DAT_003daf68->objects.root) {
    value = 0;
  } else {
    value = node->value;
  }
  return value;
}
