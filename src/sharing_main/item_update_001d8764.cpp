/* HSTMATCH module=hstp_trans_main.prx start=0x001d8764 end=0x001d89f0 symbol=FUN_001d8764 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (debug version of src/eboot/item_update_001ca238.cpp; draft of lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/event_owner.h"

struct Vec4 {
  float x, y, z, w;
};

struct Item {
  int type;
  int idx;
  char pad00[4];
  short s0c;
  unsigned char b0e;
  char pad0f[1];
  Vec4 v10;
  Vec4 v20;
};

struct SaveScene {
  char pad0000[0xa210];
  Item objects[48];      /* 0xa210 .. 0xab10 */
  Item (&Objects())[48] { return objects; }
  char padab10[0x18];
  int numObject;         /* 0xab28 */
  char padab2c[0x21];
  unsigned char active;  /* 0xab4d */
};

struct Actor {
  virtual void av0();
  virtual void av1();
  virtual void av2();
  virtual void av3();
  virtual void av4();
  virtual void av5(Vec4 *);
  virtual Vec4 *av6();
  virtual void av7(Vec4 *);
  char pad04[0x53];
  unsigned char unk57;   /* 0x57 */
};

struct RendererBase {
  virtual void rv0();
  virtual void rv1();
  virtual void rv2();
  virtual void rv3();
  virtual void rv4();
  virtual void rv5();
  virtual void rv6();
  virtual void rv7();
  virtual void rv8();
  virtual void rv9();
  virtual void rv10();
  virtual void rv11();
  virtual void rv12();
  virtual void rv13();
  virtual void rv14();
  virtual void rv15();
  virtual void rv16();
  virtual void rv17();
  virtual void rv18();
  virtual void rv19();
  virtual void rv20();
  virtual void rv21();
  virtual void rv22();
  virtual void rv23();
  virtual void rv24();
  virtual void rv25();
  virtual void rv26();
  virtual void rv27();
  virtual void rv28();
  virtual void rv29(Vec4 *);
  virtual void rv30(Vec4 *);
  virtual void rv31();
  virtual void rv32();
  virtual void rv33();
  virtual void rv34();
  virtual void rv35();
  virtual void rv36();
  virtual void rv37();
  virtual void rv38();
  virtual void rv39();
  char pad04[0xdc];
};

struct RendererTarget {
  int unk00;
};

struct Renderer : RendererBase, RendererTarget {
};

extern "C" {
extern const char DAT_00391f58[];
extern const char DAT_003927cc[];
extern const char DAT_00391fac[];
void FUN_001d0468(const char *, ...);
extern Renderer *DAT_003f3450;
void FUN_00022440(Vec4 *, Vec4 *, Vec4 *);
void FUN_001d9064(EventOwner *);
Actor *FUN_001db9e8(EventOwner *);
SaveScene *FUN_00239ea4();
void FUN_0029a5ec(Actor *, int);
void FUN_0029d320(float, int *, RendererTarget *);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001d0468(DAT_00391f58, txt, DAT_00391fac, line); for (;;) {} } } while (0)

extern "C" void FUN_001d8764(EventOwner *self)
{
  Item *it;
  Actor *obj;
  Vec4 m3;
  Vec4 m2;
  Vec4 m0;
  Vec4 m1;
  int n;
  Vec4 *p;

  HST_ASSERT((unsigned)FUN_00239ea4()->numObject < 48, DAT_003927cc, 4814);
  for (n = 0; n < FUN_00239ea4()->numObject; n++) {
    it = &FUN_00239ea4()->Objects()[n];
    if (it->type == 3) {
      obj = (Actor *)self->table[it->idx];
      if (obj != 0) {
        obj->av5(&it->v10);
        FUN_00022440(&m0, &it->v10, &it->v20);
        m3 = m0;
        obj->av7(&m3);
        obj->unk57 = it->b0e;
        FUN_0029a5ec(obj, it->s0c);
      }
    } else if (it->type == 2) {
      DAT_003f3450->rv29(&it->v10);
      FUN_00022440(&m1, &it->v10, &it->v20);
      m2 = m1;
      DAT_003f3450->rv30(&m2);
    }
  }
  if (FUN_00239ea4()->active != 0) {
    FUN_001d9064(self);
    obj = FUN_001db9e8(self);
    if (obj != 0) {
      p = obj->av6();
      DAT_003f3450->rv30(p);
      DAT_003f3450->rv39();
    }
  } else {
    self->unkf3 = 0;
  }
  if (self->unk17c != 0) {
    FUN_0029d320(0.75f, (int *)self->unk17c, DAT_003f3450);
  }
}
