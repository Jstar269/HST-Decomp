/* HSTMATCH module=hstp_trans_main.prx start=0x000de254 end=0x000de300 symbol=FUN_000de254 lang=c99 */
/* Clone of src/eboot/tree_find_000da294.c (hstclone.py tag km3): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use the inline and heap representations of the tagged string; and by an AI agent (Claude Code, claude-opus-5-6): name the first parameter, the tree itself; exact match verified; names and types await human review. */

typedef union EncodedString {
  struct {
    unsigned int tag;
    unsigned int length;
    const unsigned char *data;
  } heap;
  struct {
    unsigned char tag;
    unsigned char data[11];
  } small;
} EncodedString;

typedef struct TreeNode {
  struct TreeNode *left;
  struct TreeNode *right;
  unsigned int field_8;
  EncodedString key;
} TreeNode;

typedef struct Tree {
  int field_0;
  TreeNode *root;
} Tree;

static inline unsigned int NodeLength(const EncodedString *value)
{
  if ((value->heap.tag & 1) != 0) return value->heap.length;
  return ((unsigned int)value->small.tag << 24) >> 25;
}

extern int FUN_00003c74(const void *, int, unsigned int, const void *, unsigned int);

/* Lower bound in the tree `self`: the first node below `current` whose key is not less than `key`, or `result`. The caller
   passes the root, so the tree itself is not read. */
TreeNode * FUN_000de254(Tree *self, const EncodedString *key, TreeNode *current, TreeNode *result)
{
  TreeNode *best = result;
  if (current != 0) {
    do {
      const unsigned char *key_data;
      unsigned int key_length;
      unsigned int node_length;
      if ((key->heap.tag & 1) == 0) {
        key_data = key->small.data;
        key_length = ((unsigned int)key->small.tag << 24) >> 25;
      } else {
        key_data = key->heap.data;
        key_length = key->heap.length;
      }
      node_length = NodeLength(&current->key);
      if (FUN_00003c74(&current->key, 0, node_length, key_data, key_length) >= 0) {
        best = current;
        current = current->left;
      } else {
        current = current->right;
      }
    } while (current != 0);
  }
  return best;
}
