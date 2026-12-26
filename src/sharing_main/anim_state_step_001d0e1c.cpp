/* HSTMATCH module=hstp_trans_main.prx start=0x001d0e1c end=0x001d1050 symbol=FUN_001d0e1c lang=c++ */
/* Reconstruction by an AI agent: port of anim_state_step_001c2ac0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_00391f58[];
extern const char DAT_00392004[];
extern const char DAT_00391fac[];
extern "C" void FUN_001d0468(const char *, ...);
/* Once-per-update step of an animation-state object: nothing happens until its time (+0x8) reaches the limit (+0x6c);
   the first pass starts the target (FUN_001970ac) and resets the limit to -1; every pass steps the target (virtual
   slot 2), pushes two flags to the object behind the handle (+0x5c: mode 1 of the target; and that with the host
   check FUN_001db984 clear), and in the target's mode 4 counts +0x70 down by one per update; once it is 1 or less the
   object plays the queued entry (+0x74/+0x78) or finishes (FUN_001dbf68), and stops. Names provisional. */
struct Target {
  virtual void v0();
  virtual void v1();
  virtual void step();
  char pad[0x54 - 4];
  int mode;               /* 0x54 */
};

struct Handle {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void *v6();
};

struct Sink {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7(void *);
};

struct Host {
  char pad[0x10];
};

struct Anim {
  char pad0[8];
  int time;               /* 0x08 */
  char pad1[0x20 - 0x0c];
  Target *target;         /* 0x20 */
  char pad2[0x5c - 0x24];
  Handle *handle;         /* 0x5c */
  unsigned char f60;      /* 0x60 */
  char pad3[0x63 - 0x61];
  unsigned char started;  /* 0x63 */
  unsigned char f64;      /* 0x64 */
  unsigned char f65;      /* 0x65 */
  char pad4[0x68 - 0x66];
  int f68;                /* 0x68 */
  int limit;              /* 0x6c */
  int countdown;          /* 0x70 */
  int next0;              /* 0x74 */
  int next1;              /* 0x78 */
  char pad5[0x80 - 0x7c];
  char buf[1];            /* 0x80 */
};

extern Sink *DAT_003e48c0;
extern void *DAT_00391f48;
extern Host *DAT_003f344c;

extern "C" void FUN_0013936c(Sink *, int, int, int);
extern "C" void FUN_001970ac(Target *, int, int);
extern "C" void FUN_001d08d8(Anim *, int, int, void *, char *);
extern "C" void FUN_001dbf68(Anim *, int, int);
extern "C" int FUN_001db984(Host *);
extern "C" void FUN_00132d30(void *, bool);
extern "C" void FUN_00132fcc(void *, bool);
extern "C" void *FUN_0029a220(Handle *);

extern "C" void FUN_001d0e1c(Anim *self)
{
  if (!(self->target)) { FUN_001d0468(DAT_00391f58, DAT_00392004, DAT_00391fac, 1424); for (;;) {} }
  if (self->time < self->limit)
    return;
  if (self->started == 0) {
    FUN_001970ac(self->target, self->f68, 1);
    self->started = 1;
    self->limit = -1;
  }
  if (self->started == 0)
    return;
  self->target->step();
  if (self->handle != 0) {
    void *r = FUN_0029a220(self->handle);
    if (r != 0) {
      bool b2 = self->target->mode == 1;
      bool b3 = b2 && !FUN_001db984(DAT_003f344c);
      FUN_00132d30(FUN_0029a220(self->handle), b3);
      FUN_00132fcc(FUN_0029a220(self->handle), b2);
    }
  }
  if (self->target->mode == 4 && self->countdown < 1) {
    self->handle = 0;
    if (self->next0 >= 0) {
      FUN_001d08d8(self, self->next0, self->next1, DAT_00391f48, self->buf);
      self->next0 = -1;
      self->next1 = -1;
    } else {
      FUN_001dbf68(self, 0, 1);
    }
    self->started = 0;
  } else {
    if (self->target->mode == 4)
      self->countdown = self->countdown - 1;
    if (self->f64 == 0 && self->f65 == 0 && self->handle != 0 && DAT_003e48c0 != 0 && self->f60 == 0) {
      FUN_0013936c(DAT_003e48c0, 1, 0, 0);
      void *h = self->handle->v6();
      DAT_003e48c0->v7(h);
    }
  }
}
