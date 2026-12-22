/* HSTMATCH module=hstp_trans_main.prx start=0x001d9310 end=0x001d94ec symbol=FUN_001d9310 lang=c++ */
/* Clone of src/eboot/screen_state_update_001cad08.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Hand-written reconstruction from the disassembly (started from wip/screen_state_update_001d9310.cpp); exact match verified; names and types await human review. */
struct VC {
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
  virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
  virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
  virtual void d15(); virtual void d16(); virtual void d17();
  virtual void m();
};
struct Sub {
  int f0;
  int f4;
  int f8;
  int fc;
  int f10;
};
struct Self {
  char pad0[0xf3];
  unsigned char bf3;
  unsigned char bf4;
  unsigned char bf5;
  unsigned char bf6;
  char pad1[0x114 - 0xf7];
  char b114;
  char pad2[0x15c - 0x115];
  Sub *p15c;
};
struct Ent {
  char pad0[0x2f];
  char b2f;
  char pad1[6];
  short s36;
  short s38;
};
struct Game {
  char pad[0x1324];
  int f1324;
};
extern "C" {
extern Game *DAT_003e48b4;
extern char DAT_00392840[];
int *FUN_00157d48(int, int);
Ent *FUN_0019f8d4(int);
int FUN_0019f9ac(void);
void FUN_001daf64(Self *);
VC *FUN_001db9e8(Self *);
int FUN_0023a6f8(int, int);
int FUN_0023c648(void);
void FUN_002980f8(VC *, char *, int);
}

extern "C" void FUN_001d9310(Self *self)
{
  if (self->bf3 != 0 && (self->p15c->f4 == 0 || self->p15c->f10 == 0)) {
    self->bf3 = 0;
    VC *o = FUN_001db9e8(self);
    if (o != 0) {
      o->m();
      FUN_002980f8(o, DAT_00392840, 1);
      if (FUN_0023c648() != 0 && self->bf5 != 0) {
        self->bf4 = 1;
      }
      int ok = 0;
      int c1 = 0;
      if (DAT_003e48b4 != 0 && *FUN_00157d48(DAT_003e48b4->f1324, 0xbe) >= 2) {
        c1 = 1;
      }
      if (c1 != 0) {
        int c2 = 0;
        if (DAT_003e48b4 != 0 && *FUN_00157d48(DAT_003e48b4->f1324, 0xbf) != 0) {
          c2 = 1;
        }
        if (c2 == 0) {
          ok = 1;
          int i = 0;
          if (FUN_0019f9ac() > 0) {
            do {
              Ent *e = FUN_0019f8d4(i);
              if (e != 0 && e->b2f != 0 && FUN_0023a6f8(e->s36, e->s38) == 0) {
                ok = 0;
                break;
              }
              i++;
            } while (i < FUN_0019f9ac());
          }
        }
      }
      if (ok != 0) {
        self->bf6 = 1;
      }
      if (self->b114 != 0) {
        FUN_001daf64(self);
      }
    } else {
      if (FUN_0023c648() != 0 && self->bf5 != 0) {
        self->bf4 = 1;
      }
    }
    self->bf5 = 0;
  }
}
