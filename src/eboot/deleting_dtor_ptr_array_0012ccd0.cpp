/* HSTMATCH module=EBOOT.BIN start=0x0012ccd0 end=0x0012cde8 symbol=FUN_0012ccd0 lang=c++ */
/* Clone of src/sharing_main/deleting_dtor_ptr_array_0013813c.cpp (hstclone.py tag a0db26EBhs): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Deleting destructor: two vtable stores (main object, sub-object at +0x1320), delete of ten owned pointers whose class has a
   4-byte non-polymorphic base (vptr at +4), release of a global and of the +0x1398 member, then the sub-object and base
   destructors (flag 0) and operator delete for flag > 0. The ten deletes go through an inline for_each with an empty
   DeleteObject functor taken by value: its never-written slot gives retail's 32-byte frame (a plain loop gives 16). */
struct VB_0 { int x; };
struct VC_4 : VB_0 { virtual ~VC_4(); };
struct VC_0 { virtual ~VC_0(); };
struct Obj {
  void *vptr;
  char pad4[0x1320 - 4];
  void *vptr2;
  char pad1324[0x1398 - 0x1324];
  VC_0 *f1398;
  char pad139c[0x13a0 - 0x139c];
  VC_4 *arr[10];
};
extern "C" {
extern char DAT_00308108;
extern char DAT_00308124;
extern void *DAT_00338714;
extern int DAT_0033b574;
extern void FUN_0005ba00(void *p, int v);
extern void FUN_00140d58(Obj *self);
extern void *FUN_0028686c(void *self, short flag);
extern void *FUN_001407f0(void *self, short flag);
extern void FUN_00000a00(void *p);
}
struct DeleteObject {
  void operator()(VC_4 *p) const { delete p; }
};
template <class It, class F> inline F ForEach(It first, It last, F f)
{
  for (; first != last; ++first)
    f(*first);
  return f;
}
extern "C" Obj *FUN_0012ccd0(Obj *self, short flag)
{
  if (self != 0) {
    self->vptr = &DAT_00308108;
    self->vptr2 = &DAT_00308124;
    ForEach(self->arr, self->arr + 10, DeleteObject());
    if (DAT_00338714 != 0) {
      FUN_0005ba00(DAT_00338714, 1);
      DAT_00338714 = 0;
    }
    if (self->f1398 != 0) {
      delete self->f1398;
      self->f1398 = 0;
    }
    FUN_00140d58(self);
    DAT_0033b574 = 0;
    FUN_0028686c(&self->vptr2, 0);
    FUN_001407f0(self, 0);
    if (flag > 0)
      FUN_00000a00(self);
  }
  return self;
}
