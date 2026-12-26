/* HSTMATCH module=hstp_trans_main.prx start=0x00116d04 end=0x00116fd4 symbol=FUN_00116d04 lang=c++ */
/* Reconstruction by an AI agent: port of formation_init_0010f394.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d1384[];
extern const char DAT_002d1350[];
extern const char DAT_002d1344[];
extern "C" void FUN_00110f4c(const char *, ...);
struct ItemData { int first; short value; };

extern "C" int DAT_0037ffe4;

extern "C" void FUN_00107008(void *, void *, int);
extern "C" void FUN_001055d8(void *);
extern "C" void FUN_00116fd4(void *, int);

struct VObj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual int Get(unsigned int);
};

struct Rec {
  int f00;
  int f04;
  int f08;
  int f0c;
  short f10;
  short f12;
  short f14;
  short f16;
  short f18;
  short pad;
  int f1c;
  void *f20;
};

struct In {
  int f00;
  int f04;
  int f08;
  int f0c;
  short f10;
  short f12;
  short f14;
  short f16;
  short f18;
  short f1a;
  int f1c;
};

struct Obj {
  char pad0[4];
  VObj **list;
  char pad1[8];
  int **f10;
  int itemCount;
  char pad2[0x60 - 0x18];
  float f60;
  float f64;
  char pad3[0xfc - 0x68];
  int ffc;
  unsigned int f100;
  int f104;
  int f108;
  int f10c;
  int f110;
  char pad4[0x11c - 0x114];
  int f11c;
  int f120;
  int f124;
  int pad5;
  int f12c;
};

extern "C" void FUN_00116d04(Obj *self, In *in, int count)
{
  Rec recs[10];
  short s5;
  short s6;
  unsigned int u13;
  int i12;
  int u11;
  int u10;
  short s1;
  short s2;
  short u3;
  unsigned int n;
  short s;
  short y;
  int i;
  short q;

  u13 = in->f00;
  i12 = in->f08;
  u11 = in->f0c;
  s5 = in->f10;
  u10 = in->f1c;
  s1 = in->f12;
  s6 = in->f14;
  s2 = in->f16;
  u3 = in->f18;

  self->f60 = (float)s5;
  self->f64 = (float)s1;
  self->f10c = (short)(s6 - s5);
  self->f110 = (short)(s2 - s1);

  y = 0;
  n = self->list[i12]->Get(u11) & 0xffff;
  self->f100 = n;
  s = (short)(self->f10c - n * count);
  if (s <= 0) {
    if (count > 1) {
      self->f100 = n + s / (count - 1);
    }
    self->f108 = 0;
  } else {
    q = s / (short)count;
    self->f108 = q;
    y += (short)(q / 2);
  }
  self->f104 = self->f110;
  i = 0;
  if (count > 0) {
    do {
      recs[i].f00 = u13;
      recs[i].f04 = 0;
      recs[i].f08 = i12;
      recs[i].f0c = u11;
      recs[i].f10 = (short)(y + self->f100 * i);
      recs[i].f12 = 0;
      recs[i].f14 = (short)(self->f100 + recs[i].f10);
      recs[i].f16 = (short)(self->f104 + recs[i].f12);
      recs[i].f18 = u3;
      recs[i].f1c = u10;
      recs[i].f20 = &DAT_0037ffe4;
      i++;
    } while (i < count);
  }
  FUN_00107008(self, recs, count);
  if (!(self->itemCount > 0)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); for (;;) {} }
  self->f12c = ((ItemData *)*self->f10)->value;
  if (!(self->itemCount > 0)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); for (;;) {} }
  FUN_001055d8(*self->f10);
  if (!(self->itemCount > 0)) { FUN_00110f4c(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014); for (;;) {} }
  i = (*self->f10)[9];
  self->ffc = i;
  self->f11c = i + 10;
  self->f120 = self->ffc + 11;
  self->f124 = self->ffc + 12;
  FUN_00116fd4(self, 0x7fffffff);
}
