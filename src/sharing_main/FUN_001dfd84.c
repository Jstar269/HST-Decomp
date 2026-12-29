/* HSTMATCH module=hstp_trans_main.prx start=0x001dfd84 end=0x001dfd98 symbol=FUN_001dfd84 lang=c99 */
/* Clone of src/eboot/FUN_001d1f80.c (hstclone.py tag u4r3s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the member is an array of node pointers; exact match verified; names and types await human review. */

struct Node;

struct Unk_001dfd84 {
    char pad00[4];
    struct Node **nodes;      /* 0x04 */
};

struct Node *FUN_001dfd84(struct Unk_001dfd84 *self, int index)
{
  return self->nodes[index];
}
