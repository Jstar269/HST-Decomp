/* HSTMATCH module=hstp_trans_main.prx start=0x0006552c end=0x000655ac symbol=FUN_0006552c lang=c99 */
/* Ghidra pseudocode (hstgen.py tag v0) corrected by an AI agent (Codex, gpt-6.3-astra): type tree rotation links and preserve the tagged parent bit; exact match verified; names and types await human review. */
#include "hst/types.h"

typedef struct Node {
  struct Node *left;
  struct Node *right;
  u32 parentFlags;
} Node;

void FUN_0006552c(Node *node, Node **root)
{
  u32 flags;
  Node *child;
  Node *parent;
  Node *pivot;

  pivot = node->left;
  if (*root == node) {
    *root = pivot;
  }
  node->left = pivot->right;
  child = pivot->right;
  if (child != 0) {
    child->parentFlags = (u32)node | (child->parentFlags & 1);
  }
  flags = pivot->parentFlags;
  pivot->parentFlags = (node->parentFlags & 0xfffffffe) | (flags & 1);
  parent = (Node *)(node->parentFlags & 0xfffffffe);
  if (node == parent->left) {
    parent->left = pivot;
  } else {
    parent->right = pivot;
  }
  pivot->right = node;
  node->parentFlags = (u32)pivot | (node->parentFlags & 1);
}
