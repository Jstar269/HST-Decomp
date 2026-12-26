/* HSTMATCH module=hstp_trans_main.prx start=0x002c6ff8 end=0x002c7184 symbol=FUN_002c6ff8 lang=c++ */
/* Clone of src/eboot/vec_assign_002b7258.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* vector<Item>::assign(n, x) for an 8-byte polymorphic element of three bytes: grow and refill, or copy over
   min(n, size) elements, then erase the tail or append the rest. */
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }
template <class T> inline const T &Min_002c6ff8(const T &a, const T &b) { return b < a ? b : a; }
struct Tag {};
struct Tag2 {};

class C_002b6eb0 {
public:
  virtual void key();
  virtual ~C_002b6eb0() {}
  signed char a, b, c;
};

struct EntryVec {
  C_002b6eb0 *data;
  unsigned size;
  unsigned cap;
};

extern "C" unsigned FUN_002c7258(EntryVec *v, unsigned n);
extern "C" void FUN_002c733c(EntryVec *v, unsigned n, unsigned cap);
extern "C" void FUN_002c71f0(EntryVec *v, unsigned n, Tag);

inline void Fill_002c6ff8(C_002b6eb0 *p, unsigned m, const C_002b6eb0 &x, Tag2)
{
  for (; m != 0; --m, ++p)
    *p = x;
}

inline void Append_002c6ff8(EntryVec *v, unsigned m, const C_002b6eb0 &x, Tag2)
{
  C_002b6eb0 *p = v->data + v->size;
  for (; m != 0; --m) {
    new (p) C_002b6eb0(x);
    ++p;
    ++v->size;
  }
}

inline void AssignFill(EntryVec *v, const unsigned &n, const C_002b6eb0 &x)
{
  unsigned capacity;
  if (v->cap < n) {
    capacity = FUN_002c7258(v, n - v->cap);
  } else {
    Fill_002c6ff8(v->data, Min_002c6ff8(n, v->size), x, Tag2());
    if (v->size > n) {
      FUN_002c71f0(v, v->size - n, Tag());
      return;
    }
    Append_002c6ff8(v, n - v->size, x, Tag2());
    return;
  }
  FUN_002c733c(v, n, capacity);
  Append_002c6ff8(v, n, x, Tag2());
}
extern "C" void FUN_002c6ff8(EntryVec *v, unsigned n, const C_002b6eb0 &x, Tag)
{
  AssignFill(v, n, x);
}
