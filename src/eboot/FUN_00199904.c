/* HSTMATCH module=EBOOT.BIN start=0x00199904 end=0x00199a0c symbol=FUN_00199904 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): type the six-item allocation and its owner; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"

extern int DAT_003091b0;
extern int DAT_0030ebf4;
extern int DAT_002e1944[6];
extern int DAT_002e195c;
extern int DAT_0034179c;
extern void FUN_0001f06c(void *self);
extern void FUN_0001cad0(void *a, int b, void *c);
extern void *FUN_00000bcc(int size);
extern void *FUN_00050ff4(void *p, int a, int b);
extern void FUN_001b2bc8(void *p);
extern void FUN_00199754(void *p, int a);
extern void FUN_0001cb88(void *p);

SixItemOwner *FUN_00199904(SixItemOwner *o)
{
  SixItemGroup *group;
  int i;
  int *tab;

  FUN_0001f06c(o);
  o->vtable = &DAT_003091b0;
  o->group = 0;
  FUN_0001cad0(&DAT_0030ebf4, 1, &DAT_002e195c);
  if ((group = FUN_00000bcc(44)) != 0) {
    group->unk18 = 0;
    group->unk1c = 0;
    group->unk20 = 0;
    group->unk24 = 0;
    group->unk28 = -1;
    for (i = 0, tab = DAT_002e1944; i < 6; i++) {
      void *p = FUN_00000bcc(72);
      if (p != 0) {
        p = FUN_00050ff4(p, *tab, 0);
      }
      group->items[i] = p;
      tab++;
    }
    FUN_001b2bc8(&DAT_0034179c);
    FUN_00199754(group, 0);
  }
  o->group = group;
  FUN_0001cb88(&DAT_0030ebf4);
  return o;
}
