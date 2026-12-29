/* Game-sharing screen object (sub-objects built by its constructor) and its layout pane. */
#ifndef HST_SHARING_SCREEN_H
#define HST_SHARING_SCREEN_H

#include "hst/types.h"

#ifdef __cplusplus
/* Layout widget with virtual methods. */
struct SharingWidget {
  virtual void v0();
  virtual void SetHidden(int hidden);
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void SetDepth(float depth);
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  char pad04[0xdc - 4];
  int selected;                    /* 0xdc */
  char pade0[0xe8 - 0xe0];
  u8 decided;                      /* 0xe8 */
  u8 unke9;
  u8 moved;                        /* 0xea */
};

/* The virtual methods of the pane itself; SharingPane names its vtable, because the constructor stores it. */
struct SharingPaneMethods {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual int IsActive();
};
#else
struct SharingWidget;
#endif

/* Layout pane (0x70 bytes) loaded from the sharing layout, showing two pages. */
typedef struct SharingPane {
  const void *vtable;              /* 0x00 */
  char pad04[0x54 - 4];
  u8 unk54;                        /* 0x54 */
  u8 unk55;                        /* 0x55 */
  char pad56[2];
  struct SharingWidget *key;       /* 0x58 part of the first page named key040 */
  int state;                       /* 0x5c current state id, set by the state switch */
  struct SharingWidget *page1;     /* 0x60 sub-layout sharing1 */
  struct SharingWidget *page2;     /* 0x64 sub-layout sharing2 */
  int unk68;                       /* 0x68 */
  int unk6c;                       /* 0x6c */
} SharingPane;

typedef struct SharingScreen {
  u32 unk0;                        /* 0x00 copied from the global record at construction */
  char sub4[0x110 - 4];            /* 0x04 sub-object */
  char sub110[0x6f0 - 0x110];      /* 0x110 */
  char sub6f0[0xabc - 0x6f0];      /* 0x6f0 */
  char subabc[0xb48 - 0xabc];      /* 0xabc */
  SharingPane pane;                /* 0xb48 */
  u32 unkbb8;                      /* 0xbb8 */
  u8 unkbbc;                       /* 0xbbc */
  char padbbd[0xbc4 - 0xbbd];
  u8 unkbc4;                       /* 0xbc4 */
  char padbc5[3];
  u32 unkbc8;                      /* 0xbc8 */
} SharingScreen;

#endif
