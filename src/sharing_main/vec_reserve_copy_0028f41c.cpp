/* HSTMATCH module=hstp_trans_main.prx start=0x0028f41c end=0x0028f558 symbol=FUN_0028f41c lang=c++ */
/* Clone of src/eboot/vec_reserve_copy_0027dfac.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane dsn6; template src/eboot/vec3_reserve_copy_00115f68.cpp): 104-byte element = char[100] + 4-uchar sub-struct with a user default ctor (implicit memberwise copy: 2-per-pass lb/sb loop, then the sub-struct loaded whole), reserve callee 0x27e4c0, trailing unused empty `False` parameter gives the 48-byte frame; exact match verified; names and types await human review. */
struct Tag { char c; };
struct False {};
inline void *operator new(unsigned, void *p) { return p; }
struct Quad { unsigned char b0, b1, b2, b3; };
struct Elem { char a[100]; Quad q; Elem() {} };
struct Vec { Elem *begin; int n; int cap; };
extern "C" void FUN_0028f930(Vec *v, int a, Tag t);
extern "C" void FUN_00000a00(void *p);

extern "C" void FUN_0028f41c(Vec *self, int n, False)
{
  Vec tmp;
  Elem *p;
  Elem *end;
  Elem *d;
  tmp.begin = 0;
  tmp.n = 0;
  tmp.cap = 0;
  FUN_0028f930(&tmp, n, Tag());
  p = self->begin;
  end = self->begin + self->n;
  d = tmp.begin + tmp.n;
  for (; p < end; p++, tmp.n++, d++) {
    new (d) Elem(*p);
  }
  unsigned c = self->cap;
  self->cap = tmp.cap;
  tmp.cap = c;
  Elem *oldbegin = self->begin;
  self->begin = tmp.begin;
  tmp.begin = oldbegin;
  c = self->n;
  self->n = tmp.n;
  tmp.n = c - (int)c;
  if (tmp.begin != 0)
    FUN_00000a00(tmp.begin);
}
