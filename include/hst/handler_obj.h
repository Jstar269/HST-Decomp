/* Object driven by the state handlers around the 0x1d9000 sources: a state id, sub-buffers and two helper objects. */
#ifndef HST_HANDLER_OBJ_H
#define HST_HANDLER_OBJ_H

#ifdef __cplusplus
/* Virtual interface of the embedded helper at unk1110. */
struct HandlerSubA {
  virtual void m0();
  virtual void m1();
  virtual void m2();
  virtual void m3();
  char pad04[0x8c - 4];
};
/* Virtual interface of the object at unk119c. */
struct HandlerSubB {
  virtual void m0();
  virtual void m1();
  virtual void m2(int v);
  virtual void m3();
  virtual void m4();
  virtual void m5();
  virtual void m6();
  virtual void m7();
  virtual void m8();
  virtual void m9();
  virtual void m10();
  virtual void m11();
  virtual void m12(int v);
};
#endif

typedef struct HandlerObj {
  char pad000[0xd4];
  int unkd4;           /* 0xd4 set to 3 together with the state */
  char padd8[0x290 - 0xd8];
  char unk290[0x10];   /* 0x290 buffer passed to a helper */
  char pad2a0[0x514 - 0x2a0];
  int unk514;          /* 0x514 handle updated from the state */
  char pad518[4];
  int unk51c;          /* 0x51c set to 6 when the state is cleared */
  int state;           /* 0x520 current state id */
  char pad524[0x530 - 0x524];
  char unk530[0x10];   /* 0x530 buffer passed to a helper */
  char pad540[0x1110 - 0x540];
#ifdef __cplusplus
  HandlerSubA unk1110;
  HandlerSubB *unk119c;
#else
  char unk1110[0x8c];  /* 0x1110 embedded helper object with virtual methods */
  void *unk119c;       /* 0x119c object with virtual methods */
#endif
} HandlerObj;

#endif
