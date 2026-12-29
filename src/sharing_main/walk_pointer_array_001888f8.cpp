/* HSTMATCH module=hstp_trans_main.prx start=0x001888f8 end=0x00188978 symbol=FUN_001888f8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Codex, gpt-6.3-astra): walked typed model owners and passed the embedded model set, and by an AI agent (Claude Code, claude-opus-5-6): the array is walked with an iterator class of the kind the other list sources have; exact match verified; names and types await human review. */
#include "hst/model_set.h"

struct ModelOwner {
  char pad00[0x10];
  ModelSet model;
};

struct Iter {
  ModelOwner **p;
  Iter(ModelOwner **q) : p(q) {}
  Iter(const Iter &o) : p(o.p) {}
  Iter &operator++() { ++p; return *this; }
  ModelOwner *operator*() const { return *p; }
};
inline bool operator!=(Iter a, Iter b) { return !(a.p == b.p); }

struct View {
  char pad00[8];
  ModelOwner **data;
  int count;
  Iter begin() { return Iter(data); }
  Iter end() { return Iter(data + count); }
};

extern "C" void FUN_000938e0(ModelSet *, int);

extern "C" void FUN_001888f8(View *self)
{
  for (Iter it = self->begin(); it != self->end(); ++it)
    FUN_000938e0(&(*it)->model, -1);
}
