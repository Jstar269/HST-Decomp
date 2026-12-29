/* HSTMATCH module=hstp_trans_main.prx start=0x00108728 end=0x0010873c symbol=FUN_00108728 lang=c99 */
/* Clone of src/eboot/FUN_00102e24.c (hstclone.py tag x2): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of node pointers; exact match verified; names and types await human review. */

struct Node;

struct Unk_00108728 {
    char pad00[0x10];
    struct Node **nodes;      /* 0x10 */
};

struct Node *FUN_00108728(struct Unk_00108728 *self, int index)
{
  return self->nodes[index];
}
