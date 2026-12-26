/* HSTMATCH module=hstp_trans_main.prx start=0x00157ad0 end=0x00157be4 symbol=FUN_00157ad0 lang=c++ */
/* Clone of src/eboot/find_value_0014c100.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

struct Rec {
  char *key;
  void *value;
};

struct Iter {
  Rec *p;
  Iter(Rec *q) : p(q) {}
  Iter &operator++() { ++p; return *this; }
  Rec &operator*() const { return *p; }
};

inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.p != b.p; }

struct Cont {
  Rec *data;
  int count;
  Iter begin() { return Iter(data); }
  Iter end() { return Iter(data + count); }
};

struct ModuleCtx {
  int f0;
  int f4;
  int owned;
  int pad[3];
  int nodes[3];
};

extern "C" {
int FUN_00014934(const char *a, const char *b);
int FUN_0015827c(ModuleCtx *, Cont *, void *, int);
void FUN_0015b528(void *);
ModuleCtx *FUN_001583fc(ModuleCtx *, ModuleCtx *);
int FUN_00158308(ModuleCtx *, int);
}

struct Pred {
  const char *key;
  Pred(const char *k) : key(k) {}
  bool operator()(const Rec &r) const { return FUN_00014934(r.key, key) == 0; }
};

template <class It, class P> inline It find_if(It first, It last, P pred)
{
  while (first != last && !pred(*first))
    ++first;
  return first;
}

extern "C" int FUN_00157ad0(ModuleCtx *dest, Cont *c, const char *key, int arg)
{
  Iter it = find_if(c->begin(), c->end(), Pred(key));
  if (it == c->end())
    return FUN_0015827c(dest, 0, 0, 0);
  ModuleCtx temp;
  FUN_0015827c(&temp, c, it.p->value, arg);
  dest->owned = 0;
  FUN_0015b528(&dest->nodes);
  FUN_001583fc(dest, &temp);
  FUN_00158308(&temp, -1);
  return 0;
}
