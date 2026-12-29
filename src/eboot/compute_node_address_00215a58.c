/* HSTMATCH module=EBOOT.BIN start=0x00215a58 end=0x00215ab8 symbol=FUN_00215a58 lang=c99 */
/* Reconstruction by an AI agent (external matching lane); corrected by an AI agent (Claude Code, claude-opus-5-6): typed entries and nodes; exact match verified; names and types await human review. */
typedef struct Node {
    char pad00[0x230];
} Node;

typedef struct NodeEntry {
    char pad00[0x14];
    Node *nodes;
    char pad18[0x8];
} NodeEntry;

typedef struct Character {
    char pad00[0x14];
    signed char index;
} Character;

extern NodeEntry *DAT_0034a6a8;
extern Character *FUN_000b3c68();
extern int FUN_0020b62c(int);

Node *FUN_00215a58(int id)
{
  int c = FUN_000b3c68()->index;
  int n = FUN_0020b62c(id);
  NodeEntry *entry = &DAT_0034a6a8[c - 1];

  return &entry->nodes[n];
}
