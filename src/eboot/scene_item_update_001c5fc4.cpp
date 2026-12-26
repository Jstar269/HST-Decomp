/* HSTMATCH module=EBOOT.BIN start=0x001c5fc4 end=0x001c6180 symbol=FUN_001c5fc4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, restarting from wip/iter_state_001c5fc4.cpp (lane fm7): typed item vector with a free operator!=, kind test as a bool, the 65535.0f constant read off retail, the mode switch with mode preset; exact match verified; names and types await human review. */
/* Once-per-update step of a scene object: run the updater of every item of kind 2 or 3 (FUN_00286f2c, then virtual
   slot 3), then, when the scene mode (+0xc8) is 1, pick a mode number and DAT_0034a0fc from the option byte
   DAT_00341d36 (0/1/2 -> mode 2/1/0, DAT_0034a0fc 1/2/3, any other value mode 3) and apply it, and for scene mode 7 and above
   run the FUN_00234158 hook and clear a flag byte of the object at +0x15c. Names provisional. */
extern "C" void FUN_0001ebd4();
extern "C" void FUN_0001efac();
extern "C" void FUN_00286f2c(void *);
extern "C" void FUN_00292e40(void *, int);
extern "C" void FUN_002930c8(float, void *, int);
extern "C" void FUN_001b3ea4(float, void *);
extern "C" void FUN_00234158(void *, int);

extern "C" unsigned char DAT_00341d36;
extern "C" int DAT_0034a0fc;
extern "C" void *DAT_0034a820;
extern "C" int DAT_0034a678;
extern "C" char DAT_0034179c[];

struct Item {
  virtual void v08();
  virtual void v0c();
  virtual void v10();
  virtual void v14();
  virtual void v18();
  virtual void v1c();
  virtual void v20();
  virtual void v24();
  virtual void v28();
  virtual void v2c();
  virtual void v30();
  virtual int v34();
};

struct Iter {
  Item **mIt;
  Iter(Item **p) : mIt(p) {}
};
inline bool operator==(const Iter &a, const Iter &b) { return a.mIt == b.mIt; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

struct ItemVec {
  Item **data;
  int size;
  Iter begin() const { return Iter(data); }
  Iter end() { return Iter(data + size); }
};

struct Holder { char pad[0x65]; char flag; };

struct Scene {
  char pad0[0x40];
  ItemVec items;
  char pad1[0xc8 - 0x48];
  int fc8;
  char pad2[0xe4 - 0xcc];
  int fe4;
  char pad3[0x15c - 0xe8];
  Holder *f15c;
};

extern "C" void FUN_001c5fc4(Scene *self)
{
  Item *obj;
  int mode;

  FUN_0001ebd4();
  for (Iter it = self->items.begin(); it != self->items.end(); ++it.mIt) {
    obj = *it.mIt;
    bool ok = obj->v34() == 2;
    if (!ok)
      ok = obj->v34() == 3;
    if (ok) {
      FUN_00286f2c(obj);
      obj->v0c();
    }
  }
  FUN_0001efac();

  if (self->fc8 == 1) {
    mode = 3;
    switch (DAT_00341d36) {
    case 0:
      mode = 2;
      DAT_0034a0fc = 1;
      break;
    case 1:
      mode = 1;
      DAT_0034a0fc = 2;
      break;
    case 2:
      DAT_0034a0fc = 3;
      mode = 0;
      break;
    }
    FUN_00292e40(DAT_0034a820,mode);
    if (self->fe4 != 0x2a)
      FUN_002930c8(65535.0f,DAT_0034a820,1);
    FUN_001b3ea4(0.2f,DAT_0034179c);
  }

  if (self->fc8 >= 7) {
    FUN_00234158(&DAT_0034a678,self->fe4);
    self->f15c->flag = 0;
  }
}
