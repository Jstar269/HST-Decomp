/* HSTMATCH module=hstp_trans_main.prx start=0x0029a490 end=0x0029a588 symbol=FUN_0029a490 lang=c++ */
/* Clone of src/eboot/reset_if_active_00288cf4.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

extern "C" {
void FUN_001354c4(void *, int, int, int);
void FUN_00157be4(void *, int, int, void *);
void FUN_001583fc(int, void *);
void FUN_00158308(void *, int);
}

struct Derived;

struct Obj {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10();
  virtual int state();
  int f4;
  int f8;
  int fc;
  char pad10[0x2c];
  int f3c;

  bool IsActive() { return state() == 2 || state() == 3; }
  Derived *AsDerived();
};

struct Base0 {
  char pad[0xe0];
};

struct Derived : Base0, Obj {};

inline Derived *Obj::AsDerived()
{
  return IsActive() ? static_cast<Derived *>(this) : 0;
}

extern "C" void FUN_0029a490(Obj *self)
{
  if (self->IsActive()) {
    FUN_001354c4(self->AsDerived(), 0, -1, 0);
  }
  if (self->f4 != 0) {
    char local[36];
    FUN_00157be4(local, self->f4, self->f3c, self);
    FUN_001583fc(self->fc, local);
    FUN_00158308(local, -1);
  }
}
