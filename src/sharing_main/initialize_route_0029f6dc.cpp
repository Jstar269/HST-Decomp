/* HSTMATCH module=hstp_trans_main.prx start=0x0029f6dc end=0x0029f7f4 symbol=FUN_0029f6dc lang=c++ */
/* Clone of src/eboot/initialize_route_0028df14.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag a1) corrected by an AI agent: typed the virtual dispatches, float argument, and module data address; readability pass; exact match verified; names and types await human review. */
#include "hst/types.h"

extern u32 DAT_003751d4;
struct RouteObj;
struct Sub;
extern "C" void FUN_0001dc34(int,int);
extern "C" void FUN_0001de88(int,int,int);
extern "C" void FUN_00108e6c(float,RouteObj *);
extern "C" void FUN_00108f54(RouteObj *,int);
extern "C" void FUN_001090f4(RouteObj *,int);
extern "C" void FUN_001c1f44(int *,int);
extern "C" void FUN_00291b78(Sub *,int,int);
extern "C" void FUN_002924a0(Sub *);
extern "C" void FUN_00292bf8(Sub *);
extern "C" void FUN_0029f83c(RouteObj *,int);
extern "C" int DAT_003eaad8;

struct V30 {
  virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
  virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
  virtual void m8(); virtual void m9(); virtual void m10();
};
struct V10 { virtual void m0(); virtual void m1(); virtual void m2(); };
struct V0C { virtual void m0(); virtual void m1(int); };

/* Sub-object that the route object points at. */
struct Sub {
  char pad0[0x615];
  unsigned char unk615;     /* 0x615 */
  char pad616[6];
  unsigned int unk61c;      /* 0x61c */
};

struct RouteObj {
  char pad0[0x54];
  unsigned char unk54;      /* 0x54 */
  unsigned char unk55;      /* 0x55 */
  char pad56[2];
  V30 *unk58;               /* 0x58 */
  char pad5c[0x640 - 0x5c];
  Sub *sub;                 /* 0x640 */
  char pad644[0x65c - 0x644];
  V0C *unk65c;              /* 0x65c */
};

/* Sets up the route: configures the sub-object, runs the fixed setup calls and the virtual calls. */
extern "C" void FUN_0029f6dc(RouteObj *self)
{
  FUN_002924a0(self->sub);
  FUN_00291b78(self->sub,2,1);
  self->sub->unk61c = 1;
  self->sub->unk615 = 1;
  FUN_00292bf8(self->sub);
  FUN_00108e6c(1010.0f,self);
  FUN_001090f4(self,0xffffffff);
  FUN_0001dc34(DAT_003751d4,0x2000);
  FUN_0001de88(DAT_003751d4,0x2000,1);
  if (self->unk58 != (V30 *)0x0) {
    self->unk58->m10();
  }
  self->unk54 = 1;
  self->unk55 = 0;
  FUN_00108f54(self,0);
  ((V10 *)self)->m2();
  FUN_001090f4(self,0x10);
  self->unk65c->m1(1);
  FUN_0029f83c(self,0);
  FUN_001c1f44(&DAT_003eaad8,4);
}
