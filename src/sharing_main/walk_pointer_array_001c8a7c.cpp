/* HSTMATCH module=hstp_trans_main.prx start=0x001c8a7c end=0x001c8af8 symbol=FUN_001c8a7c lang=c++ */
/* Clone of src/eboot/walk_pointer_array_001bad34.cpp (hstclone.py tag u1r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): typed walk, and by an AI agent (Claude Code, claude-opus-5-6): iterators compared by reference, no copy constructor; exact match verified; names and types await human review. */
struct MenuChara;

struct Iter {
  MenuChara **p;
  Iter(MenuChara **q) : p(q) {}
  Iter &operator++() { ++p; return *this; }
  MenuChara *operator*() const { return *p; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.p == b.p; }
inline bool operator!=(const Iter &a, const Iter &b) { return !(a == b); }

struct View {
  char pad00[4];
  MenuChara **data;
  int count;
  Iter begin() const { return Iter(data); }
  Iter end() const { return Iter(data + count); }
};

extern "C" void FUN_002143b4(MenuChara *, int);

extern "C" void FUN_001c8a7c(View *self)
{
  for (Iter it = self->begin(); it != self->end(); ++it)
    FUN_002143b4(*it, 2);
}
