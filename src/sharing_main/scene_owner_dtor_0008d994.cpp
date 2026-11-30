/* HSTMATCH module=hstp_trans_main.prx start=0x0008d994 end=0x0008db80 symbol=FUN_0008d994 lang=c++ */
/* Clone of src/eboot/scene_owner_dtor_0008c248.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (restructured from the near miss wip/draft_0008d994.c); exact match verified; matching idiom: the null test of each inlined member destructor is written four times (nested inlined destructor layers); names and types await human review. */
extern "C" {
extern char DAT_003b0388;
extern int DAT_003ba2c4;
extern int DAT_003f3b20;
extern int DAT_003f3b50;
extern void FUN_00000788(...);
extern void FUN_00000a00(...);
extern void FUN_000429c8(...);
extern void FUN_0005c688(...);
extern void FUN_000658cc(...);
extern void FUN_0006778c(...);
extern void FUN_00108310(...);
extern void FUN_001a0920(...);
extern void FUN_001c6940(...);
extern void FUN_0020c8c4(...);
extern void FUN_00291588(...);
extern void FUN_002a32e8(...);
extern void FUN_00057904(...);
}
struct VC_0 { virtual ~VC_0(); };
struct VC_1 { virtual ~VC_1(); };
struct VC_2 { virtual ~VC_2(); };
struct VC_3 { virtual ~VC_3(); };
extern VC_0 *DAT_003e1a00;
extern VC_1 *DAT_003ea914;

struct Leaf { int a[4]; };
struct Pair {
  void *vptr;
  int pad04[3];
  Leaf l10;
  Leaf l20;
};
struct Inner { int *p; };
struct Head { char pad[4]; Inner **q; };
struct Obj {
  VC_2 *f0;
  char pad04[0xc];
  char arr[4][0x1b0];
  char m6d0[0x990 - 0x6d0];
  Pair m990;
  char pad9b0[0x9cc - 0x9b0 - 0x10];
  int *f9cc;
};

extern "C" Obj *FUN_0008d994(Obj *self, short flag)
{
  if (self != 0) {
    if (DAT_003e1a00 != 0) {
      delete DAT_003e1a00;
      DAT_003e1a00 = 0;
    }
    if (DAT_003ea914 != 0) {
      delete DAT_003ea914;
      DAT_003ea914 = 0;
    }
    if (DAT_003f3b20 != 0) {
      FUN_00291588(DAT_003f3b20, 1);
      DAT_003f3b20 = 0;
    }
    FUN_001a0920();
    FUN_00108310(*(*(int ***)((char *)self->f0 + 4)));
    if (self->f0 != 0) {
      delete self->f0;
      self->f0 = 0;
    }
    if (self->f9cc != 0) {
      FUN_001c6940(self->f9cc, 1);
      self->f9cc = 0;
    }
    FUN_0020c8c4(0);
    FUN_000429c8(DAT_003ba2c4);
    if (DAT_003f3b50 != 0) {
      FUN_002a32e8(DAT_003f3b50);
    }
    if (&self->m990 != 0) {
      self->m990.vptr = &DAT_003b0388;
      if (&self->m990.l20 != 0 && &self->m990.l20 != 0 && &self->m990.l20 != 0 && &self->m990.l20 != 0) {
        FUN_0006778c(&self->m990.l20, 0);
      }
      if (&self->m990.l10 != 0 && &self->m990.l10 != 0 && &self->m990.l10 != 0 && &self->m990.l10 != 0) {
        FUN_0006778c(&self->m990.l10, 0);
      }
      FUN_000658cc(&self->m990, 0);
    }
    FUN_0005c688(self->arr[4], -1);
    FUN_00000788((char *)self + 0x10, FUN_00057904, 0x1b0, 4);
    if (flag > 0) FUN_00000a00(self);
  }
  return self;
}
