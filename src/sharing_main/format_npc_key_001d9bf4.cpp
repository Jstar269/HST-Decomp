/* HSTMATCH module=hstp_trans_main.prx start=0x001d9bf4 end=0x001d9d14 symbol=FUN_001d9bf4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct NameObj {
  virtual void d0();
  virtual void d1();
  virtual void d2();
  virtual void d3();
  virtual void d4();
  virtual void d5();
  virtual void d6();
  virtual void d7();
  virtual void d8();
  virtual void d9();
  virtual void d10();
  virtual int kind();
  void *unk04;
  char pad08[0x28];
  unsigned int idx;
};

struct NameMgr {
  char pad0[0x64];
  const char **names;
  unsigned int count;
};

extern "C" {
extern char DAT_00391f58[];
extern char DAT_0039284c[];
extern char DAT_00392854[];
extern char DAT_00391fac[];
extern char DAT_00391ff0[];
extern char DAT_00392870[];
void FUN_001d0468(const char *, const char *, const char *, int);
int *FUN_00157e10(void *, int);
void FUN_000143b0(char *, const char *, const char *, const char *, int);
void FUN_000149a8(char *, const char *);
}

extern "C" void FUN_001d9bf4(NameMgr *self, char *out, NameObj *obj, const char *suffix)
{
  if (obj == 0) {
    FUN_001d0468(DAT_00391f58, DAT_0039284c, DAT_00391fac, 5253);
    for (;;) {
    }
  }
  if (obj->kind() == 3) {
    unsigned int idx = obj->idx;
    if (idx >= self->count) {
      FUN_001d0468(DAT_00391f58, DAT_00392854, DAT_00391fac, 5260);
      for (;;) {
      }
    }
    const char *label = self->names[idx] != 0 ? self->names[idx] : DAT_00391ff0;
    int *val = FUN_00157e10(obj->unk04, 8);
    FUN_000143b0(out, DAT_00392870, label, suffix, *val);
  } else {
    FUN_000149a8(out, suffix);
  }
}
