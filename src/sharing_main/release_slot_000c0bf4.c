/* HSTMATCH module=hstp_trans_main.prx start=0x000c0bf4 end=0x000c0c80 symbol=FUN_000c0bf4 lang=c99 */
/* Reconstruction by an AI agent: port of release_slot_000bd6a4.c from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
typedef struct {
  int pad;
  void *dst;
  void *src;
  int len;
  unsigned char flag;
} Node;

typedef struct {
  char pad00[0x1dc];
  Node *slots[1];
} SlotOwner;

extern const char DAT_0037b7e4[];
extern const char DAT_0037b818[];
extern const char DAT_0037be40[];
extern void FUN_00011090(void *, void *, unsigned);
extern void FUN_000bd6f0(const char *, ...);

int FUN_000c0bf4(SlotOwner *self, int param_2)
{
  Node *p = self->slots[param_2];

  if (p == 0)
    return 0;
  if (p->flag != 0) {
    if (!(p->src != 0)) {
      FUN_000bd6f0(DAT_0037b7e4, DAT_0037be40, DAT_0037b818, 1359);
      for (;;) {
      }
    }
    FUN_00011090(p->dst, p->src, p->len);
    self->slots[param_2]->flag = 0;
  }
  return 1;
}
