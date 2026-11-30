/* HSTMATCH module=hstp_trans_main.prx start=0x001c4c28 end=0x001c4dc0 symbol=FUN_001c4c28 lang=c++ */
/* Clone of src/eboot/step_pair_001b6f68.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (restructured from the near miss wip/draft_001c4c28.c: float arguments 0.0f/0.03f, typed globals); exact match verified; names and types await human review. */
struct A { char pad[0xa4]; int fa4; char pada8[8]; unsigned char fb0; };
struct B { char pad[0x40]; int f40; };
extern "C" {
extern A *DAT_003e1e84;
extern B *DAT_003e19f0;
extern char DAT_003eaad8;
extern void FUN_000632dc(int);
extern int FUN_000e30f8(A *);
extern int FUN_000e3144(A *);
extern void FUN_001c0018(void *, int *);
extern void FUN_001c00d4(float, void *, int *);
extern void FUN_001c0ce8(void *, int);
extern void FUN_001c2280(void *, float, float);
extern void FUN_001c230c(void *);
extern void FUN_001c2404(void *, float, float);
extern int FUN_001c2444(void *);
extern void FUN_001c6408(void *);
extern void FUN_001c71e4(void *, void *, void *, void *);
}
struct Self {
  char pad00[0x3c];
  int f3c;
  int f40;
  int f44;
  char pad48[0xc];
  int f54;
  char pad58[0x20];
  unsigned char f78;
  char pad79[7];
  int f80;
};

extern "C" void FUN_001c4c28(Self *self)
{
  if (DAT_003e1e84->fb0 != 0 && DAT_003e19f0->f40 != 7) {
    if (DAT_003e1e84->fa4 != 0 && DAT_003e1e84->fa4 != 1) {
      FUN_001c0ce8(&DAT_003eaad8, 0x99);
      if (self->f54 >= 0) {
        FUN_001c0018(&DAT_003eaad8, &self->f54);
        self->f54 = -1;
      }
      self->f80 = 3;
    }
    if (FUN_000e30f8(DAT_003e1e84) != 0) {
      FUN_001c2280(&DAT_003eaad8, 0.0f, 0.03f);
      if (self->f78 == 0) {
        FUN_001c2404(&DAT_003eaad8, 0.0f, 0.03f);
      }
    }
  }
  if (FUN_001c2444(&DAT_003eaad8) == 0x25 && DAT_003e19f0->f40 != 7) {
    FUN_001c230c(&DAT_003eaad8);
  }
  if (FUN_000e3144(DAT_003e1e84) != 0) {
    FUN_000632dc(3);
  }
  FUN_001c6408(self);
  FUN_001c00d4(0.5f, &DAT_003eaad8, (int *)((char *)self + 100));
  int out;
  int b;
  int *a;
  a = &self->f40;
  b = self->f44;
  FUN_001c71e4(&out, (char *)self + 0x3c, &b, &a);
}
