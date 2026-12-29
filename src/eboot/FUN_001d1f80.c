/* HSTMATCH module=EBOOT.BIN start=0x001d1f80 end=0x001d1f94 symbol=FUN_001d1f80 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag s64a) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of node pointers; exact match verified; names and types await human review. */

struct Node;

struct Unk_001d1f80 {
    char pad00[4];
    struct Node **nodes;      /* 0x04 */
};

struct Node *FUN_001d1f80(struct Unk_001d1f80 *self, int index)
{
  return self->nodes[index];
}
