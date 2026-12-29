/* HSTMATCH module=EBOOT.BIN start=0x0006a208 end=0x0006a254 symbol=FUN_0006a208 lang=c99 */
/* Clone of src/sharing_main/FUN_0006b76c.c (hstclone.py tag c20r) corrected by an AI agent (Codex, gpt-6.3-astra): looked up an object in the resource tree and checked its end sentinel; exact match verified; names and types await human review. */
#include "hst/tree_map.h"

typedef struct {
  TreeMap assets;
  char buffer[0xc];
  TreeMap objects;
} ResourceManager;

extern ResourceManager *DAT_00331c28;
extern void FUN_0006b200(TreeNode **, TreeMap *, const int *);

u32 FUN_0006a208(int id)
{
  u32 value;
  TreeNode *node;
  int key;

  key = id;
  FUN_0006b200(&node, &DAT_00331c28->objects, &key);
  if (node == (TreeNode *)&DAT_00331c28->objects.root) {
    value = 0;
  } else {
    value = node->value;
  }
  return value;
}
