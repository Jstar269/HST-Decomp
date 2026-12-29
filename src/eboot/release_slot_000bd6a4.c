/* HSTMATCH module=EBOOT.BIN start=0x000bd6a4 end=0x000bd704 symbol=FUN_000bd6a4 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): index the slot table, and by an AI agent (Claude Code, claude-opus-5-6): name the array before the element is taken; exact match verified; names and types await human review. */
typedef struct {
  int pad;
  void *dst;
  void *src;
  int len;
  unsigned char flag;
} Node;

typedef struct {
  char pad00[0x1dc];
  Node *slots[];
} SlotOwner;

extern void FUN_00011090(void *, void *, unsigned);

int FUN_000bd6a4(SlotOwner *self, int index)
{
  Node **slots = self->slots;
  Node **slot = &slots[index];
  Node *p = *slot;

  if (p == 0)
    return 0;
  if (p->flag != 0) {
    FUN_00011090(p->dst, p->src, p->len);
    (*slot)->flag = 0;
  }
  return 1;
}
