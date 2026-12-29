/* HSTMATCH module=hstp_trans_main.prx start=0x001a63f8 end=0x001a6500 symbol=FUN_001a63f8 lang=c99 */
/* Clone of src/eboot/FUN_00199904.c (hstclone.py tag dsn45): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): type the six-item allocation and its owner; exact match verified; names and types await human review. */

#include "hst/inp_panes.h"

extern int DAT_003b247c;
extern int DAT_003b7ebc;
extern int DAT_00389148[6];
extern int DAT_00389160;
extern int DAT_003eaad8;
extern void FUN_0001ec44(void *self);
extern void FUN_0001c684(void *a, int b, void *c);
extern void *FUN_00000bcc(int size);
extern void *FUN_00051908(void *p, int a, int b);
extern void FUN_001c0cf8(void *p);
extern void FUN_001a6248(void *p, int a);
extern void FUN_0001c73c(void *p);

SixItemOwner *FUN_001a63f8(SixItemOwner *o)
{
  SixItemGroup *group;
  int i;
  int *tab;

  FUN_0001ec44(o);
  o->vtable = &DAT_003b247c;
  o->group = 0;
  FUN_0001c684(&DAT_003b7ebc, 1, &DAT_00389160);
  if ((group = FUN_00000bcc(44)) != 0) {
    group->unk18 = 0;
    group->unk1c = 0;
    group->unk20 = 0;
    group->unk24 = 0;
    group->unk28 = -1;
    for (i = 0, tab = DAT_00389148; i < 6; i++) {
      void *p = FUN_00000bcc(72);
      if (p != 0) {
        p = FUN_00051908(p, *tab, 0);
      }
      group->items[i] = p;
      tab++;
    }
    FUN_001c0cf8(&DAT_003eaad8);
    FUN_001a6248(group, 0);
  }
  o->group = group;
  FUN_0001c73c(&DAT_003b7ebc);
  return o;
}
