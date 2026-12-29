/* HSTMATCH module=EBOOT.BIN start=0x001a0d78 end=0x001a1068 symbol=FUN_001a0d78 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the byte table of the source record is indexed and an entry is filled through a member function; exact match verified; names and types await human review. */
/* Collects one 12-byte item for each slot that qualifies into the list, then rebuilds the list in the order of the scores,
   which FUN_0001cfa4 sorts as pairs of score and index, and swaps it in (sibling: build_sorted_items_001a1068.cpp). */
#pragma opt_strength_reduction off
struct Tag {};
struct Alloc {};
struct Src {
  char pad[8];
  short f8;
  char pad0a[8];
  signed char flags[0x28 - 0x12];
};
struct Entry {
  int id;
  int score;
  int f8;
  Entry() {
    score = 0;
    id = 0;
    f8 = 0;
  }
  void Set(int a, int b) { id = a; score = b; f8 = 0; }
};
struct PtrVec;
extern "C" void FUN_001a63a8(PtrVec *, const Entry *const *, Tag);
struct PtrVec {
  const Entry **data;
  unsigned size;
  unsigned cap;
  const Entry *&at(unsigned i) { return data[i]; }
  unsigned Size() const { return size; }
  void shrink(int n, Alloc) { size -= n; }
  void push_back(const Entry *const &x, Tag) {
    if (size < cap) {
      size++;
      data[size - 1] = x;
    } else {
      FUN_001a63a8(this, &x, Tag());
    }
  }
};
struct Pair {
  unsigned key;
  unsigned idx;
};
extern "C" {
extern void *DAT_0034a7ec;
extern unsigned FUN_0027edb4(void *);
extern Src *FUN_0027edbc(void *, int);
extern unsigned char *FUN_0016b4c0(int);
extern void FUN_001a63ec(PtrVec *, unsigned);
extern void FUN_001a64e8(PtrVec *, int);
extern void FUN_0001cfa4(Pair *, int, int);
extern void FUN_001a0d78(PtrVec *vec, int a1, int tab, int sel, int flag);
}

void FUN_001a0d78(PtrVec *vec, int a1, int tab, int sel, int flag)
{
  Pair buf[1024];
  Entry *item;
  PtrVec tmp;
  const Entry *elem;
  unsigned n;
  int i;
  unsigned j;
  unsigned k;

  n = FUN_0027edb4(DAT_0034a7ec);
  if (vec->cap < n)
    FUN_001a63ec(vec, n);
  for (i = 0; i < (int)n; i++) {
    Src *s = FUN_0027edbc(DAT_0034a7ec, i);
    if (s != 0) {
      bool ok = false;
      if (flag != 0) {
        ok = true;
      } else {
        unsigned char *p = FUN_0016b4c0(i);
        if (*p - 4U < 2) {
          ok = true;
        } else if (a1 != 0 && s->flags[tab] == 2) {
          ok = true;
        } else if (sel != 0 && sel == i) {
          ok = true;
        }
      }
      if (ok) {
        item = new Entry;
        item->Set(i, s->f8);
        vec->push_back(item, Tag());
      }
    }
  }
  j = 0;
  if (vec->size != 0) {
    Pair *q = buf;
    do {
      q->key = vec->at(j)->score;
      q->idx = j;
      j++;
      q++;
    } while (j < vec->Size());
  }
  FUN_0001cfa4(buf, 0, vec->size - 1);
  tmp.data = 0;
  tmp.size = 0;
  tmp.cap = 0;
  if (tmp.cap < n)
    FUN_001a63ec(&tmp, n);
  k = 0;
  if (vec->size != 0) {
    Pair *q = buf;
    do {
      elem = vec->at(q->idx);
      tmp.push_back(elem, Tag());
      k++;
      q++;
    } while (k < vec->Size());
  }
  {
    unsigned t;
    t = vec->cap; vec->cap = tmp.cap; tmp.cap = t;
    const Entry **d = vec->data; vec->data = tmp.data; tmp.data = d;
    t = vec->size; vec->size = tmp.size; tmp.size = t;
    int m = tmp.size;
    tmp.shrink(m, Alloc());
  }
  FUN_001a64e8(&tmp, 0);
}
