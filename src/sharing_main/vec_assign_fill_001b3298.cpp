/* HSTMATCH module=hstp_trans_main.prx start=0x001b3298 end=0x001b3500 symbol=FUN_001b3298 lang=c++ */
/* Clone of src/eboot/vec_assign_fill_001a5ccc.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
/* vector<Elem>::assign(n, x): when n exceeds the capacity grow and reallocate, then append n copies; otherwise
   copy-assign min(n, size) elements, then erase the tail or append n - size copies. The body lives in an inline
   function taking n by const reference (size and n are read into locals once before the tail is erased or appended), with empty by-value tag parameters on the helpers. Names provisional. */
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }
template <class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
struct Tag {};
struct Tag2 {};
struct Name {
  char text[32];
};
struct Elem {
  unsigned char unk00;
  int unk04;
  unsigned char unk08;
  unsigned char unk09;
  unsigned char unk0a;
  int unk0c;
  Name name;
  Elem(const Elem &o)
    : unk00(o.unk00), unk04(o.unk04), unk08(o.unk08), unk09(o.unk09), unk0a(o.unk0a), unk0c(o.unk0c), name(o.name) {}
  Elem &operator=(const Elem &o)
  {
    unk00 = o.unk00;
    unk04 = o.unk04;
    unk08 = o.unk08;
    unk09 = o.unk09;
    unk0a = o.unk0a;
    unk0c = o.unk0c;
    name = o.name;
    return *this;
  }
};
struct Vec {
  Elem *data_;
  unsigned size_;
  unsigned cap_;
};
extern "C" {
unsigned FUN_001b45f4(Vec *v, unsigned n);
void FUN_001b46d8(Vec *v, unsigned n, unsigned cap);
void FUN_001b45e4(Vec *v, unsigned n, Tag t);
}
inline void Erase(Vec *v, unsigned k, Tag2) { FUN_001b45e4(v, k, Tag()); }
inline void Fill(Elem *p, unsigned m, const Elem &x, Tag2)
{
  for (; m != 0; --m, ++p)
    *p = x;
}
inline void Append(Vec *v, unsigned n, const Elem &x, Tag2)
{
  Elem *p = v->data_ + v->size_;
  for (; n != 0; --n) {
    new (p) Elem(x);
    ++p;
    ++v->size_;
  }
}
inline void AssignFill(Vec *v, const unsigned &n, const Elem &x)
{
  unsigned c;
  if (v->cap_ < n) {
    c = FUN_001b45f4(v, n - v->cap_);
  } else {
    Fill(v->data_, Min(n, v->size_), x, Tag2());
    unsigned size = v->size_;
    unsigned count = n;
    if (size > count) {
      Erase(v, size - count, Tag2());
      return;
    }
    Append(v, count - size, x, Tag2());
    return;
  }
  FUN_001b46d8(v, n, c);
  Append(v, n, x, Tag2());
}
extern "C" void FUN_001b3298(Vec *v, unsigned n, const Elem &x)
{
  AssignFill(v, n, x);
}
