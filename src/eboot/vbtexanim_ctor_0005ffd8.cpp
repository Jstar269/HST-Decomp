/* HSTMATCH module=EBOOT.BIN start=0x0005ffd8 end=0x00060138 symbol=FUN_0005ffd8 lang=c++ */
/* Reconstruction by an AI agent: port of vbtexanim_ctor_00060dc8.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

struct Tag {};
struct PtrVec;
extern "C" void FUN_00054510(PtrVec *, void *const *, Tag);
struct PtrVec {
  void **data;
  unsigned size;
  unsigned cap;
  void push_back(void *const &x)
  {
    if (size < cap) {
      size++;
      data[size - 1] = x;
    } else {
      FUN_00054510(this, &x, Tag());
    }
  }
};

struct TexAnim {
  void *vptr;
  unsigned char f4;
  int f8;
  int fc;
  int f10;
  int f14;
  int f18;
  int width;
  int height;
  int frames;
  PtrVec m_Texture;
  void *buf;
  int f38;
};

extern char DAT_00307070[];
extern unsigned char DAT_0031136c;
extern char DAT_00311170[];
extern "C" void *FUN_0004f52c(void *, const char *, int, int);
extern "C" int FUN_0004ff14(void *, void *, int);
extern "C" int FUN_0004ff6c(void *, void *, int);
extern "C" void *FUN_00000a90(unsigned);


extern "C" TexAnim *FUN_0005ffd8(TexAnim *self, const char **names, int p3, int p4, int p5, int p6, int p7)
{
  self->vptr = DAT_00307070;
  self->m_Texture.data = 0;
  self->m_Texture.size = 0;
  self->m_Texture.cap = 0;
  self->f4 = 0;
  self->f8 = p5;
  self->fc = 0;
  self->f10 = 0;
  self->f14 = p3;
  self->f18 = p4;
  self->width = 480;
  self->height = 272;
  self->frames = p6;
  self->f38 = p7;
  for (int i = 0; names[i]; i++) {
    DAT_0031136c = 0;
    void *t = FUN_0004f52c(DAT_00311170, names[i], 0, 0);
    DAT_0031136c = 1;
    self->m_Texture.push_back(t);
  }
  void *t0 = self->m_Texture.data[0];
  self->width = FUN_0004ff14(DAT_00311170, t0, 0);
  self->height = FUN_0004ff6c(DAT_00311170, t0, 0);
  self->buf = FUN_00000a90(self->frames * (self->width * self->height));
  return self;
}
