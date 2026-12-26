/* HSTMATCH module=hstp_trans_main.prx start=0x00107170 end=0x001072d8 symbol=FUN_00107170 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct SpriteTexEntry {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual short get_w(int); /* +0x18 */
  virtual short get_h(int); /* +0x1c */
  int pad04;
  short w08; /* +0x08 */
  short pad0a;
  short h0c; /* +0x0c */
};

struct SpriteDrawHost {
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12();
  virtual void draw(int, int, short, short, short, short, int, int, int, int, const char *); /* +0x3c */
  SpriteTexEntry **entries; /* +0x04 */
  int ready; /* +0x08 */
};

extern "C" {
extern char DAT_0037f75c[];
extern char DAT_0037f7a4[];
extern char DAT_0037f86c[];
extern char DAT_0037f888[];
extern char DAT_0037f89c[];
void FUN_0010532c(const char *, ...);
}

extern "C" void FUN_00107170(SpriteDrawHost *self, int idx, int sub, short x, short y, int color, int flags)
{
  if (self->ready == 0) {
    FUN_0010532c(DAT_0037f86c);
  }
  if (self->ready == 0) {
    FUN_0010532c(DAT_0037f75c, DAT_0037f888, DAT_0037f7a4, 788);
    for (;;) {
    }
  }
  SpriteTexEntry *e = self->entries[idx];
  short w;
  short h;
  if (sub < 0) {
    w = e->w08;
    h = e->h0c;
  } else {
    w = e->get_w(sub);
    h = e->get_h(sub);
  }
  self->draw(idx, sub, x, y, (short)(x + w), (short)(y + h), color, flags, 0, 0, DAT_0037f89c);
}
