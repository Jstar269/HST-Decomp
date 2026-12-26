/* HSTMATCH module=hstp_trans_main.prx start=0x001d4390 end=0x001d4578 symbol=FUN_001d4390 lang=c++ */
/* Reconstruction by an AI agent: port of scene_item_update_001c5fc4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern "C" char DAT_00391f58[], DAT_0039232c[], DAT_00391fac[];
extern "C" void FUN_001d0468(const char *, ...);

/* Once-per-update step of a scene object: run the updater of every item of kind 2 or 3 (FUN_00298628, then virtual
   slot 3), then, when the scene mode (+0xc8) is 1, pick a mode number and DAT_003f3434 from the option byte
   DAT_003eb06e (0/1/2 -> mode 2/1/0, DAT_003f3434 1/2/3, any other value mode 3) and apply it, and for scene mode 7 and above
   run the FUN_00244258 hook and clear a flag byte of the object at +0x15c. Names provisional. */
extern "C" void FUN_0001e7ac();
extern "C" void FUN_0001eb84();
extern "C" void FUN_00298628(void *);
extern "C" void FUN_002a444c(void *, int);
extern "C" void FUN_002a46d4(float, void *, int);
extern "C" void FUN_001c2130(float, void *);
extern "C" void FUN_00244258(void *, int);

extern "C" unsigned char DAT_003eb06e;
extern "C" int DAT_003f3434;
extern "C" void *DAT_003f3b50;
extern "C" int DAT_003f39a8;
extern "C" char DAT_003eaad8[];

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

extern "C" void FUN_001d4390(Scene *self)
{
  Item *obj;
  int mode;

  FUN_0001e7ac();
  for (Iter it = self->items.begin(); it != self->items.end(); ++it.mIt) {
    obj = *it.mIt;
    bool ok = obj->v34() == 2;
    if (!ok)
      ok = obj->v34() == 3;
    if (ok) {
      FUN_00298628(obj);
      obj->v0c();
    }
  }
  FUN_0001eb84();

  if (self->fc8 == 1) {
    mode = 3;
    switch (DAT_003eb06e) {
    case 0:
      mode = 2;
      DAT_003f3434 = 1;
      break;
    case 1:
      mode = 1;
      DAT_003f3434 = 2;
      break;
    case 2:
      DAT_003f3434 = 3;
      mode = 0;
      break;
    }
    FUN_002a444c(DAT_003f3b50,mode);
    if (self->fe4 != 0x2a)
      FUN_002a46d4(65535.0f,DAT_003f3b50,1);
    FUN_001c2130(0.2f,DAT_003eaad8);
  }

  if (self->fc8 >= 7) {
    if (self->fe4 < 0) {
        FUN_001d0468(DAT_00391f58, DAT_0039232c, DAT_00391fac, 3282);
        for (;;) {}
    }
    FUN_00244258(&DAT_003f39a8,self->fe4);
    self->f15c->flag = 0;
  }
}
