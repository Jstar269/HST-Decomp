/* HSTMATCH module=hstp_trans_main.prx start=0x00049f8c end=0x0004a050 symbol=FUN_00049f8c lang=c++ */
/* Clone of src/eboot/FUN_00049fbc.cpp (hstclone.py tag om1): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Rec {
  char pad[48];
  float v;
  char pad2[12];
};

struct VObj {
  virtual void *f0();
  virtual void *f1();
  virtual void *f2();
  virtual void *f3();
  virtual int *f4();
  char pad[132];
  float f88;
};

struct Obj {
  VObj *f0;
  int pad;
  int f8;
  int fC;
  int f10;
  int f14;
  int f18;
  int f1c;
};

extern float DAT_00376014;
extern float DAT_00376018;

static inline float Clamp(float v, const float &lo, const float &hi)
{
  return v < lo ? lo : (v > hi ? hi : v);
}

extern "C" float FUN_00049f8c(Obj *self)
{
  float r;
  if (self->f8 >= 0 && self->f1c >= 0) {
    VObj *obj = self->f0;
    float scale = obj->f88;
    int *rec = obj->f4();
    float val = -((Rec *)rec)[self->f1c].v;
    val = val * scale;
    r = Clamp(val, DAT_00376014, DAT_00376018);
  } else {
    r = 1.0f;
  }
  return r;
}
