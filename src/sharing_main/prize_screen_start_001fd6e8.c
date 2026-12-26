/* HSTMATCH module=hstp_trans_main.prx start=0x001fd6e8 end=0x001fd828 symbol=FUN_001fd6e8 lang=c99 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/prize_screen.h"

extern int DAT_003ba2c4;
extern int DAT_003f4910;
extern char DAT_00396764[];
extern char DAT_0039676c[];
extern char DAT_003963d4[];
extern char DAT_0039679c[];
extern char DAT_00396428[];
extern void FUN_00000020(const char *);
extern void FUN_001fbc18(const char *, ...);
extern void FUN_000429c8(int);
extern void FUN_000426c0(int, int, int);
extern void *FUN_00000bcc(int);
extern void *FUN_00228118(void *);
extern void FUN_00200d58(PrizeScreen *);
extern void FUN_00207044(PrizeScreen *);
extern void FUN_0020a040(PrizeSub *, int, int);
extern void FUN_0020a0f4(PrizeSub *);
extern void FUN_001fd828(PrizeScreen *);
extern void FUN_0020de38(void);
extern void FUN_002bd7ec(int);
extern void FUN_00000028(void);

void FUN_001fd6e8(PrizeScreen *self)
{
  void *obj;

  FUN_00000020(DAT_00396764);
  FUN_001fbc18(DAT_0039676c);
  FUN_000429c8(DAT_003ba2c4);
  FUN_000426c0(DAT_003ba2c4, 0x200, 0x100);
  self->unk515 = 0;
  self->unk516 = 0;
  self->unk517 = 0;
  self->unk817c = 0;
  self->unk8198 = 0;
  self->unk558 = 0;
  self->unk3e8 = 0;
  self->unk3f8 = 0;
  self->unk3ec = 0;
  self->unk3fc = 0;
  self->unk3f0 = 0;
  self->unk400 = 0;
  self->unk3f4 = 0;
  self->unk404 = 0;
  self->unk520 = 0;
  if (self->obj != 0) {
    FUN_001fbc18(DAT_003963d4, DAT_0039679c, DAT_00396428, 1740);
    for (;;) {
    }
  }
  obj = FUN_00000bcc(0x20);
  if (obj != 0)
    obj = FUN_00228118(obj);
  self->obj = obj;
  FUN_00200d58(self);
  FUN_00207044(self);
  FUN_0020a040(&self->sub, 1, 1);
  FUN_0020a0f4(&self->sub);
  FUN_001fd828(self);
  FUN_0020de38();
  FUN_002bd7ec(DAT_003f4910);
  FUN_00000028();
}
