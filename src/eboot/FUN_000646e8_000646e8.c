/* HSTMATCH module=EBOOT.BIN start=0x000646e8 end=0x00064768 symbol=FUN_000646e8 lang=c99 */
/* Clone of src/sharing_main/FUN_000655ac_000655ac.c (hstclone.py tag u5cr2e): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): rotate linked tree nodes and retain the parent tag bit; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
  struct Node *left;
  struct Node *right;
  u32 parentFlags;
} Node;

void FUN_000646e8(Node *node, Node **root)
{
  Node *child;
  Node *parent;
  Node *right = node->right;
  if (*root == node)
    *root = right;
  node->right = right->left;
  child = right->left;
  if (child != 0)
    child->parentFlags = (u32)node | (child->parentFlags & 1);
  right->parentFlags = (node->parentFlags & ~1u) | (right->parentFlags & 1);
  parent = (Node *)(node->parentFlags & ~1u);
  if (node == parent->left)
    parent->left = right;
  else
    parent->right = right;
  right->left = node;
  node->parentFlags = (u32)right | (node->parentFlags & 1);
}
