/* HSTMATCH module=hstp_trans_main.prx start=0x0006c774 end=0x0006c7e8 symbol=FUN_0006c774 lang=c99 */
/* Clone of src/eboot/FUN_0006b18c.c: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (Claude Code, claude-opus-5-6): typed the tree and its nodes; exact match verified; names and types await human review. */
typedef struct Node {
  struct Node *left;
  struct Node *right;
  struct Node *parent;
  int key;                  /* 0x0c */
} Node;

typedef struct Tree {
  int size;
  Node end;                 /* 0x04 its left is the root */
} Tree;

extern Node *FUN_0006d6e4(Tree *tree, const int *key, Node *root, Node *end);

/* Finds the node with a key; gives the end node when there is none. */
void FUN_0006c774(Node **found, Tree *tree, const int *key)
{
  Node *node = FUN_0006d6e4(tree, key, tree->end.left, &tree->end);

  if (node == &tree->end || *key < node->key) {
    *found = &tree->end;
  } else {
    *found = node;
  }
}
