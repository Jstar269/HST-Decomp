/* HSTMATCH module=hstp_trans_main.prx start=0x000655ac end=0x0006562c symbol=FUN_000655ac lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0); corrected by an AI agent (Codex, gpt-6.3-astra): rotate linked tree nodes and retain the parent tag bit; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
  struct Node *left;
  struct Node *right;
  u32 parentFlags;
} Node;

void FUN_000655ac(Node *node, Node **root)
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
