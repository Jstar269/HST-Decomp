/* Rows of the judge database and the vector that holds them. C++ only; names provisional. */
#ifndef HST_JUDGE_ENTRY_H
#define HST_JUDGE_ENTRY_H

extern "C" void *FUN_000114c0(void *to, int value, unsigned size); /* memset */

inline void *operator new(unsigned, void *p) { return p; }

/* One row: a "got" flag (-1 when unused), the table number and the id. The class name stays, because the compiler derives
   the name of the class table from it. */
class C_002b6eb0 {
public:
  virtual void key();
  virtual ~C_002b6eb0() {}
  signed char got, no, id;
  C_002b6eb0() { FUN_000114c0(this, 0, sizeof(*this)); got = -1; id = -1; }
};

struct EntryVec {
  C_002b6eb0 *data;
  unsigned size;
  unsigned cap;
  C_002b6eb0 &operator[](unsigned i) { return data[i]; }
  unsigned Size() const { return size; }
};

#endif
