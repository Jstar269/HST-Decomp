/* HSTMATCH module=EBOOT.BIN start=0x00102e24 end=0x00102e38 symbol=FUN_00102e24 lang=c99 */
/* Ghidra pseudocode (hstgen.py tag probe2) corrected by an AI agent: a script replaced the fixed-offset casts with typed members; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of node pointers; exact match verified; names and types await human review. */

struct Node;

struct Unk_00102e24 {
    char pad00[0x10];
    struct Node **nodes;      /* 0x10 */
};

struct Node *FUN_00102e24(struct Unk_00102e24 *self, int index)
{
  return self->nodes[index];
}
