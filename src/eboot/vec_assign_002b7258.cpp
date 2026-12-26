/* HSTMATCH module=EBOOT.BIN start=0x002b7258 end=0x002b73e4 symbol=FUN_002b7258 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8); exact match verified; names and types await human review. */
/* Looks like a container or algorithm template; its origin is not proven. */
/* vector<Item>::assign(n, x) for an 8-byte polymorphic element of three bytes: grow and refill, or copy over
   min(n, size) elements, then erase the tail or append the rest. */
#pragma inline_depth(8)
inline void *operator new(unsigned, void *p) { return p; }
template <class T> inline const T &Min_002b7258(const T &a, const T &b) { return b < a ? b : a; }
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

extern "C" unsigned FUN_002b74b8(EntryVec *v, unsigned n);
extern "C" void FUN_002b759c(EntryVec *v, unsigned n, unsigned cap);
extern "C" void FUN_002b7450(EntryVec *v, unsigned n, Tag);

inline void Fill_002b7258(C_002b6eb0 *p, unsigned m, const C_002b6eb0 &x, Tag2)
{
  for (; m != 0; --m, ++p)
    *p = x;
}

inline void Append_002b7258(EntryVec *v, unsigned m, const C_002b6eb0 &x, Tag2)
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
    capacity = FUN_002b74b8(v, n - v->cap);
  } else {
    Fill_002b7258(v->data, Min_002b7258(n, v->size), x, Tag2());
    if (v->size > n) {
      FUN_002b7450(v, v->size - n, Tag());
      return;
    }
    Append_002b7258(v, n - v->size, x, Tag2());
    return;
  }
  FUN_002b759c(v, n, capacity);
  Append_002b7258(v, n, x, Tag2());
}
extern "C" void FUN_002b7258(EntryVec *v, unsigned n, const C_002b6eb0 &x, Tag)
{
  AssignFill(v, n, x);
}
