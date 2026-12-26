/* HSTMATCH module=hstp_trans_main.prx start=0x001072d8 end=0x00107364 symbol=FUN_001072d8 lang=c++ helpers=FUN_0010532c@0x0010532c-0x00105358 */
/* Reconstruction by an AI agent from the disassembly (helpers= places static FUN_0010532c); exact match verified; names and types await human review. */
extern char DAT_0037f86c[];
extern char DAT_0037f75c[];
extern char DAT_0037f888[];
extern char DAT_0037f7a4[];
extern "C" static void FUN_0010532c(...) { }

struct Cast {
  virtual ~Cast();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k);
  int x;
  int y;
};

extern "C" void FUN_001072d8(Cast *p, int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k)
{
  if (p->y == 0) {
    FUN_0010532c(DAT_0037f86c);
  }
  if (p->y == 0) {
    FUN_0010532c(DAT_0037f75c, DAT_0037f888, DAT_0037f7a4, 818);
    for (;;) {
    }
  }
  p->v13(a, b, c, d, e, f, g, h, i, j, k);
}
