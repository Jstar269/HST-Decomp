/* Shared lobby script object lookup structures (Sharing debug build bounds check). */
#ifndef HST_LOBBY_FIND_H
#define HST_LOBBY_FIND_H

#include "hst/vec.h"

struct LobbyObj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(const Float4 *); /* +0x1c */
  virtual const Float4 *v6();      /* +0x20 */
  virtual void v7(const Float4 *); /* +0x24 */
  virtual void v8();
  virtual void v9();
  virtual int v10();
  virtual int v11();               /* +0x34 */
  virtual void v12();
  virtual int v13();
  virtual void v14(float);         /* +0x40 */
  virtual void v15(unsigned char); /* +0x44 */
  char pad04[0x3c];
  int unk40;           /* 0x40 */
  char pad44[0x0c];
  float unk50;         /* 0x50 */
  unsigned char unk54; /* 0x54 */
  char pad55[2];
  unsigned char unk57; /* 0x57 */
};

struct LobbyPBase {
  virtual void p00(); virtual void p01(); virtual void p02(); virtual void p03();
  virtual void p04(); virtual void p05(); virtual void p06(); virtual void p07();
  virtual void p08(); virtual void p09(); virtual void p10(); virtual void p11();
  virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
  virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
  virtual void p20(); virtual void p21(); virtual void p22(); virtual void p23();
  virtual void p24(); virtual void p25(); virtual void p26(); virtual void p27();
  virtual void p28(); virtual void p29(); virtual void p30(); virtual void p31();
  virtual void p32(); virtual void p33(); virtual void p34(); virtual void p35();
  virtual void p36(); virtual void p37(); virtual void p38(); virtual void p39();
  virtual void p40(Float4 *, int, int); /* +0xa8 */
  char pad04[0xdc];
};

struct LobbyPlayer : LobbyPBase, LobbyObj {
  char pad138[0x1e4 - 0x138];
  float unk1e4; /* 0x1e4 */
  float unk1e8; /* 0x1e8 */
  char pad1ec[0x334 - 0x1ec];
  int unk334; /* 0x334 */
};

struct LobbyMgr {
  char pad0[0x4c];
  LobbyObj **objs;
  unsigned int count;
};

struct LobbyCtx {
  int unk0;
  int unk4;
  int unk8;
  LobbyObj *obj;
};

struct LobbyWaitTask {
  virtual ~LobbyWaitTask();                    /* +0x08 */
  virtual int step(float dt, LobbyCtx *ctx);   /* +0x0c */
};

#endif
