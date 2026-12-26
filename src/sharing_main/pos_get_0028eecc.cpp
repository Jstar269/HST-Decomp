/* HSTMATCH module=hstp_trans_main.prx start=0x0028eecc end=0x0028f028 symbol=FUN_0028eecc lang=c++ */
/* Reconstruction by an AI agent: port of pos_get_0027db5c.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_002d20e8[];
extern const char DAT_002d20d0[];
extern const char DAT_002d20b8[];
extern "C" void FUN_0028f028(const char *, ...);

struct Vec4 { float x; float y; float z; float w; };

struct Elem {
  virtual void d0();
  virtual void d1();
  virtual void d2();
  virtual void d3();
  virtual void d4();
  virtual void d5();
  virtual Vec4 *GetPos();
};

struct Mgr_0028eecc {
  virtual void m0();
  virtual void m1();
  virtual void m2();
  virtual void m3();
  virtual void m4();
  virtual void m5();
  virtual void m6();
  virtual void m7();
  virtual void m8();
  virtual void m9();
  virtual void m10();
  virtual void m11();
  virtual void m12();
  virtual void m13();
  virtual void m14();
  virtual void m15();
  virtual void m16();
  virtual void m17();
  virtual void m18();
  virtual void m19();
  virtual void m20();
  virtual void m21();
  virtual void m22();
  virtual void m23();
  virtual void m24();
  virtual void m25();
  virtual void m26();
  virtual void m27();
  virtual void m28();
  virtual void m29();
  virtual void m30();
  virtual void m31();
  virtual void m32();
  virtual void m33();
  virtual void m34();
  virtual void m35();
  virtual void m36();
  virtual Vec4 *GetPos();
};

extern "C" {
struct ObjectList { char pad[76]; Elem **items; unsigned count; };
extern ObjectList *DAT_003f344c;
extern Mgr_0028eecc *DAT_003f3450;
}

extern "C" void FUN_0028eecc(Vec4 *out, int unused, int mode, int idx)
{
  Vec4 v;
  Vec4 *p;

  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 0.0f;
  v.w = 1.0f;
  switch (mode) {
  case 1:
    if (DAT_003f344c != 0 && idx >= 0) {
      if (!((unsigned)idx < DAT_003f344c->count)) { FUN_0028f028(DAT_002d20e8, DAT_002d20d0, DAT_002d20b8, 94); for (;;) {} }
      Elem *e = DAT_003f344c->items[idx];
      if (e != 0) {
        p = e->GetPos();
        float z = p->z;
        float x = p->x;
        float y = p->y;
        v.z = z;
        v.x = x;
        v.y = y;
        v.w = p->w;
      }
    } else {
      if (DAT_003f3450 != 0) {
        p = DAT_003f3450->GetPos();
      } else {
        p = &v;
      }
      float z = p->z;
      float x = p->x;
      float y = p->y;
      v.z = z;
      v.x = x;
      v.y = y;
      v.w = p->w;
    }
    break;
  case 0:
  default:
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    break;
  }
  *out = v;
}
