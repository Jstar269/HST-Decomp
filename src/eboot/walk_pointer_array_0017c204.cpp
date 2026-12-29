/* HSTMATCH module=EBOOT.BIN start=0x0017c204 end=0x0017c284 symbol=FUN_0017c204 lang=c++ */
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

extern "C" void FUN_00091c48(ModelSet *, int);

extern "C" void FUN_0017c204(View *self)
{
  for (Iter it = self->begin(); it != self->end(); ++it)
    FUN_00091c48(&(*it)->model, -1);
}
